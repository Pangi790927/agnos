#ifndef TERM_SIGNAL_H
#define TERM_SIGNAL_H

#include <cstdint>

#include "co_utils.h"

#include "term_base.h"

/* Turns process signals into events for the app. */

namespace term
{

struct resize_t : public event_t {
    int cols, rows;
};

enum signal_e : int32_t {
    SIGNAL_INT,
    SIGNAL_TERM,
    SIGNAL_HUP,
    SIGNAL_WINCH,
};

struct signal_t : public event_t {
    signal_e sig;
};

struct signal_state_t;

using signal_state_p = std::shared_ptr<signal_state_t>;

/* Blocks the handled signals and returns the state used to await them. */
signal_state_p init_signals();

/* Restores the signals blocked by init_signals. */
void shutdown_signals(signal_state_p s);

/* Awaits the next signal event: a resize or a stop signal. */
co::task<event_p> wait_signal(signal_state_p s);

/* Returns the resize event in ev, or nullptr if ev is not a resize event. */
const resize_t *get_resize_event(const event_p &ev);

/* Returns the signal event in ev, or nullptr if ev is not a stop-signal event. */
const signal_t *get_signal_event(const event_p &ev);

}

#endif
