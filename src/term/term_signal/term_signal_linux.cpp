#include "priv_term_signal.h"

#include <signal.h>
#include <sys/signalfd.h>
#include <unistd.h>

namespace term
{

struct signal_platform_t {
    sigset_t old_mask;
};

signal_state_p init_signals()
{
    auto s = std::make_shared<signal_state_t>();
    auto p = std::make_shared<signal_platform_t>();

    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);
    sigaddset(&mask, SIGTERM);
    sigaddset(&mask, SIGHUP);
    sigaddset(&mask, SIGWINCH);

    if (sigprocmask(SIG_BLOCK, &mask, &p->old_mask) < 0)
        return nullptr;

    int fd = signalfd(-1, &mask, SFD_NONBLOCK | SFD_CLOEXEC);

    if (fd < 0) {
        sigprocmask(SIG_SETMASK, &p->old_mask, nullptr);
        return nullptr;
    }

    s->fd = fd;
    s->platform = p;
    return s;
}

void shutdown_signals(signal_state_p s)
{
    if (!s)
        return;

    if (s->fd >= 0)
        close(s->fd);

    signal_platform_t *p = s->platform.get();

    if (p)
        sigprocmask(SIG_SETMASK, &p->old_mask, nullptr);
}

}
