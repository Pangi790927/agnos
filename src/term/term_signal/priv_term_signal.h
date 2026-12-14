#ifndef PRIV_TERM_SIGNAL_H
#define PRIV_TERM_SIGNAL_H

#include <memory>

#include "term_signal.h"

namespace term
{

/* Platform part of the signal state, defined by term_signal_<platform>.cpp. */
struct signal_platform_t;

struct signal_state_t {
    int fd = -1;
    std::shared_ptr<signal_platform_t> platform;
};

}

#endif
