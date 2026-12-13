#ifndef TERM_H
#define TERM_H

#include "co_utils.h"

#include "term_base.h"
#include "term_drawing.h"
#include "term_input.h"
#include "term_signal.h"

/* agregates things, the main component, for example waits for multiple events */

namespace term
{

struct session_t {
    std::shared_ptr<void> priv_state;
};

session_p create_session();
co::task<event_p> wait_event(session_p s);

/* Returns the session's drawing state, borrowed: valid while s lives. */
drawing_state_t *drawing_state(session_p s);

}

#endif
