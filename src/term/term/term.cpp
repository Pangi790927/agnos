#include "term.h"

#include <deque>
#include <memory>

#include "co_utils.h"

namespace term
{

struct session_state_t {
    input_state_p input;
    drawing_state_p drawing;
    signal_state_p signal;

    std::deque<event_p> queue;
    co::sem_p sem;
    bool started = false;

    ~session_state_t()
    {
        if (drawing)
            shutdown_drawing(drawing);

        if (input)
            shutdown_input(input);

        if (signal)
            shutdown_signals(signal);
    }
};

static event_p make_resize(drawing_state_p drawing)
{
    auto ev = std::make_shared<resize_t>();
    ev->sz = sizeof(resize_t);
    ev->type = EVENT_RESIZE;

    ev->size = terminal_size(drawing.get());
    return ev;
}

static co::task_t input_source(std::shared_ptr<session_state_t> st)
{
    while (true) {
        event_p ev = co_await wait_input(st->input);
        st->queue.push_back(ev);
        st->sem->signal();

        if (!ev)
            co_return 0;
    }
}

static co::task_t signal_source(std::shared_ptr<session_state_t> st)
{
    while (true) {
        event_p ev = co_await wait_signal(st->signal);

        if (!ev) {
            st->queue.push_back(event_p{});
            st->sem->signal();
            co_return 0;
        }

        bool stop = false;

        if (ev->type == EVENT_SIGNAL) {
            const signal_t *sig = get_signal_event(ev);

            if (sig && sig->sig == SIGNAL_WINCH)
                ev = make_resize(st->drawing);
            else
                stop = true;
        }

        st->queue.push_back(ev);
        st->sem->signal();

        if (stop)
            co_return 0;
    }
}

session_p create_session()
{
    auto st = std::make_shared<session_state_t>();

    st->signal = init_signals();
    st->input = init_input();
    st->drawing = init_drawing();

    if (!st->signal || !st->input || !st->drawing) {
        DBG("term: session init failed (signal=%d input=%d drawing=%d)",
                st->signal != nullptr, st->input != nullptr, st->drawing != nullptr);
        return nullptr;
    }

    st->queue.push_back(make_resize(st->drawing));

    auto s = std::make_shared<session_t>();
    s->priv_state = st;
    return s;
}

co::task<event_p> wait_event(session_p s)
{
    if (!s)
        co_return event_p{};

    auto st = std::static_pointer_cast<session_state_t>(s->priv_state);

    if (!st->started) {
        st->started = true;
        st->sem = co_await co::create_sem(0);
        co_await co::sched(input_source(st));
        co_await co::sched(signal_source(st));
    }

    while (st->queue.empty())
        co_await st->sem->wait();

    event_p ev = st->queue.front();
    st->queue.pop_front();
    co_return ev;
}

drawing_state_t *drawing_state(session_p s)
{
    if (!s)
        return nullptr;

    auto st = std::static_pointer_cast<session_state_t>(s->priv_state);
    return st->drawing.get();
}

const resize_t *get_resize_event(const event_p &ev)
{
    if (!ev || ev->type != EVENT_RESIZE || ev->sz != sizeof(resize_t))
        return nullptr;

    return static_cast<const resize_t *>(ev.get());
}

}
