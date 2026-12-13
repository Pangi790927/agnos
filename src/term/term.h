#ifndef TERM_H
#define TERM_H

#include "co_utils.h"

#include "term_base.h"

/* agregates things, the main component, for example waits for multiple events */

namespace term
{

struct session_t {
    std::shared_ptr<void> priv_state;
};

using session_p = std::shared_ptr<session_t>;

session_p term::create_session();
co::task<event_p> wait_event(session_p s);

}

#endif
