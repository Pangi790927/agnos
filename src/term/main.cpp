#include "term.h"

static bool is_exit_key(const term::key_t *key)
{
    if (!key || key->key != term::KEY_CHAR)
        return false;

    return key->ch == 'c' && (key->mods & term::KEY_MOD_CTRL);
}

static co::task_t term_main(term::session_p session)
{
    term::drawing_state_t *draw = term::drawing_state(session);

    while (true) {
        term::event_p ev = co_await term::wait_event(session);

        if (!ev || ev->type == term::EVENT_SIGNAL)
            break;

        if (ev->type == term::EVENT_KEY) {
            if (is_exit_key(term::get_key_event(ev)))
                break;
        } else if (ev->type == term::EVENT_MOUSE) {
            const term::mouse_t *mouse = term::get_mouse_event(ev);

            if (mouse && mouse->mouse_type == term::MOUSE_CLICK)
                term::draw_char(draw, mouse->pos, 'a', 0xff00ff, 0x00ff00);
        }
    }

    co_await co::force_stop(0);
    co_return 0;
}

int main()
{
    /* Declared before pool so pool is destroyed first: its teardown unwinds the suspended
    coroutines, then session's destructor restores the terminal. Keep this order. */
    term::session_p session = term::create_session();

    if (!session) {
        DBG("term: failed to create session");
        return -1;
    }

    co::pool_p pool = co::create_pool();
    pool->sched(term_main(session));
    co::run_e ret = pool->run();

    return ret == co::RUN_OK || ret == co::RUN_STOPPED ? 0 : -1;
}
