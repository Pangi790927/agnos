#include "term_drawing.h"

#include <sys/ioctl.h>
#include <unistd.h>

namespace term
{

vec2_t terminal_size(drawing_state_t *s)
{
    (void)s;

    winsize ws{};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) < 0)
        return vec2_t{0, 0};

    return vec2_t{ws.ws_col, ws.ws_row};
}

}
