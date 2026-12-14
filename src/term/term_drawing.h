#ifndef TERM_DRAWING_H
#define TERM_DRAWING_H

#include <cstdint>

#include "term_base.h"
#include "term_misc.h"

/* draws things inside the terminal */

namespace term
{

struct drawing_state_t;
using drawing_state_p = std::shared_ptr<drawing_state_t>;

/* Enters drawing mode: alternate screen and hidden cursor. */
drawing_state_p init_drawing();

/* Leaves drawing mode. */
void shutdown_drawing(drawing_state_p s);

/* Returns the current terminal size; x is cols, y is rows. */
vec2_t terminal_size(drawing_state_t *s);

/* Draws ch at pos, with the given foreground and background RGB colours. */
void draw_char(drawing_state_t *s, vec2_t pos, char ch, uint32_t fg, uint32_t bg);

}

#endif
