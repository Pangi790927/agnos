#ifndef TERM_INPUT_H
#define TERM_INPUT_H

#include <cstdint>

#include "term_base.h"
#include "term_misc.h"

/* Gives mouse/keyboard input from the terminal */

namespace term
{

enum mouse_e : int32_t {
    MOUSE_NONE,
    MOUSE_CLICK
};

struct mouse_t : public event_t {
    mouse_e mouse_type;
    point_t pos;
};

/* Returns the mouse event in ev, or nullptr if ev is not a mouse event. */
const mouse_t *get_mouse_event(const event_p &ev);

}

#endif
