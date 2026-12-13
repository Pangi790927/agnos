#ifndef TERM_BASE_H
#define TERM_BASE_H

#include <cstddef>
#include <cstdint>
#include <memory>

/* Holds the base elements of the app, all components will know and be able to use those */

namespace term
{

struct session_t;

using session_p = std::shared_ptr<session_t>;

enum event_e : int32_t {
    EVENT_NONE,
    EVENT_KEY,
    EVENT_MOUSE,
    EVENT_RESIZE,
    EVENT_SIGNAL,
};

/* header for events going around inside the terminal, meant to be inherited */
struct event_t {
    size_t sz;
    event_e type;
};

using event_p = std::shared_ptr<event_t>;

}

#endif
