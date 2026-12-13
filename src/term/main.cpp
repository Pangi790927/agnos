#include "term.h"

int main(int argc, char const *argv[])
{
    auto session = term::create_session();

    while (true) {
        auto ev = co_await term::wait_event(session);

        if (!ev) {
            DBG("App closed");
            break;
        }

        if (ev->type == term::EVENT_MOUSE &&
                term::get_mouse_event(ev)->mouse_type == term::MOUSE_CLICK)
        {
            term::point_t pos = term::get_mouse_event(ev)->pos;
            term::draw_char(pos, 'a', 0xff00ff /*rgb*/, 0x00ff00);
        }
    }

    return 0;
}
