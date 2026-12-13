#ifndef TERM_INPUT_H
#define TERM_INPUT_H

#include <cstdint>

#include "co_utils.h"

#include "term_base.h"
#include "term_misc.h"

/* Gives mouse/keyboard input from the terminal */

namespace term
{

enum key_e : int32_t {
    KEY_NONE,
    KEY_CHAR,
    KEY_ENTER,
    KEY_TAB,
    KEY_BACKSPACE,
    KEY_ESCAPE,
    KEY_INSERT,
    KEY_DELETE,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_HOME,
    KEY_END,
    KEY_PAGE_UP,
    KEY_PAGE_DOWN,
    KEY_F1,
    KEY_F2,
    KEY_F3,
    KEY_F4,
    KEY_F5,
    KEY_F6,
    KEY_F7,
    KEY_F8,
    KEY_F9,
    KEY_F10,
    KEY_F11,
    KEY_F12,
};

enum key_mod_e : uint8_t {
    KEY_MOD_CTRL  = 1,
    KEY_MOD_ALT   = 2,
    KEY_MOD_SHIFT = 4,
};

struct key_t : public event_t {
    key_e key;
    uint32_t ch;      // meaningful only when key == KEY_CHAR
    uint8_t mods;     // key_mod_e bits
};

enum mouse_e : int32_t {
    MOUSE_NONE,
    MOUSE_CLICK
};

struct mouse_t : public event_t {
    mouse_e mouse_type;
    point_t pos;
};

/* Returns the key event in ev, or nullptr if ev is not a key event. */
const key_t *get_key_event(const event_p &ev);

/* Returns the mouse event in ev, or nullptr if ev is not a mouse event. */
const mouse_t *get_mouse_event(const event_p &ev);

struct input_state_t;

using input_state_p = std::shared_ptr<input_state_t>;

/* Enters input mode: raw terminal and mouse reporting. */
input_state_p init_input();

/* Leaves input mode. */
void shutdown_input(input_state_p s);

/* Awaits the next input event; nullptr when input closes. */
co::task<event_p> wait_input(input_state_p s);

}

#endif
