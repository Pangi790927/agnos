#include "priv_term_input.h"

#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

#include <cstring>

namespace term
{

struct input_platform_t {
    termios orig;
    int orig_flags = -1;
    bool raw = false;
};

input_state_p init_input()
{
    auto s = std::make_shared<input_state_t>();
    auto p = std::make_shared<input_platform_t>();

    if (tcgetattr(STDIN_FILENO, &p->orig) < 0)
        return nullptr;

    termios raw = p->orig;
    cfmakeraw(&raw);

    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) < 0)
        return nullptr;

    p->raw = true;
    p->orig_flags = fcntl(STDIN_FILENO, F_GETFL, 0);

    if (p->orig_flags >= 0)
        fcntl(STDIN_FILENO, F_SETFL, p->orig_flags | O_NONBLOCK);

    const char *enable = "\x1b[?1000h\x1b[?1006h";
    ssize_t unused = write(STDOUT_FILENO, enable, std::strlen(enable));
    (void)unused;

    s->fd = STDIN_FILENO;
    s->platform = p;
    return s;
}

void shutdown_input(input_state_p s)
{
    if (!s)
        return;

    const char *disable = "\x1b[?1006l\x1b[?1000l";
    ssize_t unused = write(STDOUT_FILENO, disable, std::strlen(disable));
    (void)unused;

    input_platform_t *p = s->platform.get();

    if (!p)
        return;

    if (p->raw)
        tcsetattr(STDIN_FILENO, TCSANOW, &p->orig);

    if (p->orig_flags >= 0)
        fcntl(STDIN_FILENO, F_SETFL, p->orig_flags);
}

}
