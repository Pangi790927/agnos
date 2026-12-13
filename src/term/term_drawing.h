#ifndef TERM_DRAWING_H
#define TERM_DRAWING_H

#include <cstdint>

#include "term_misc.h"

/* draws things inside the terminal */

namespace term
{

/* Draws ch at pos, with the given foreground and background RGB colours. */
void draw_char(point_t pos, char ch, uint32_t fg, uint32_t bg);

}

#endif
