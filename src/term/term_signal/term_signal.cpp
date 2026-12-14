#include "priv_term_signal.h"

#include <signal.h>
#include <sys/signalfd.h>

#include "co_utils.h"

namespace term
{

static event_p make_signal(signal_e sig)
{
    auto ev = std::make_shared<signal_t>();
    ev->sz = sizeof(signal_t);
    ev->type = EVENT_SIGNAL;
    ev->sig = sig;
    return ev;
}

co::task<event_p> wait_signal(signal_state_p s)
{
    if (!s)
        co_return event_p{};

    signalfd_siginfo info{};
    ssize_t n = co_await co::read(s->fd, &info, sizeof(info));

    if (n != static_cast<ssize_t>(sizeof(info)))
        co_return event_p{};

    switch (info.ssi_signo) {
    case SIGINT:
        co_return make_signal(SIGNAL_INT);
    case SIGTERM:
        co_return make_signal(SIGNAL_TERM);
    case SIGHUP:
        co_return make_signal(SIGNAL_HUP);
    case SIGWINCH:
        co_return make_signal(SIGNAL_WINCH);
    default:
        co_return event_p{};
    }
}

const signal_t *get_signal_event(const event_p &ev)
{
    if (!ev || ev->type != EVENT_SIGNAL || ev->sz != sizeof(signal_t))
        return nullptr;

    return static_cast<const signal_t *>(ev.get());
}

}
