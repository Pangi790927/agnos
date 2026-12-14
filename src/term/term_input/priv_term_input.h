#ifndef PRIV_TERM_INPUT_H
#define PRIV_TERM_INPUT_H

#include <deque>
#include <memory>
#include <string>

#include "term_input.h"

namespace term
{

/* Platform part of the input state, defined by term_input_<platform>.cpp. */
struct input_platform_t;

struct input_state_t {
    int fd = 0;
    std::shared_ptr<input_platform_t> platform;
    std::string pending;
    std::deque<event_p> queue;
};

/* Parses every complete event out of pending into queue. */
void parse_input(input_state_t *s);

}

#endif
