#include "term_drawing.h"

#include <cstdio>
#include <memory>

namespace term
{

struct drawing_state_t {
};

drawing_state_p init_drawing()
{
    const char *setup = "\x1b[?1049h\x1b[?25l\x1b[2J";
    std::fputs(setup, stdout);
    std::fflush(stdout);
    return std::make_shared<drawing_state_t>();
}

void shutdown_drawing(drawing_state_p s)
{
    if (!s)
        return;

    const char *restore = "\x1b[?25h\x1b[?1049l";
    std::fputs(restore, stdout);
    std::fflush(stdout);
}

void draw_char(drawing_state_t *s, vec2_t pos, char ch, uint32_t fg, uint32_t bg)
{
    if (!s)
        return;

    unsigned fr = (fg >> 16) & 0xff;
    unsigned fgc = (fg >> 8) & 0xff;
    unsigned fb = fg & 0xff;
    unsigned br = (bg >> 16) & 0xff;
    unsigned bgc = (bg >> 8) & 0xff;
    unsigned bb = bg & 0xff;

    std::fprintf(stdout,
            "\x1b[%d;%dH\x1b[38;2;%u;%u;%um\x1b[48;2;%u;%u;%um%c\x1b[0m",
            pos.y + 1, pos.x + 1, fr, fgc, fb, br, bgc, bb, ch);
    std::fflush(stdout);
}

}
