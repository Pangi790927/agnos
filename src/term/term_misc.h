#ifndef TERM_MISC_H
#define TERM_MISC_H

/* Diverse miscellaneous utilities for use inside the terminal */

namespace term
{

struct vec2_t {
    int x, y;

    vec2_t operator+(const vec2_t &o) const;
    vec2_t operator-(const vec2_t &o) const;
    vec2_t &operator+=(const vec2_t &o);
    vec2_t &operator-=(const vec2_t &o);

    bool operator==(const vec2_t &o) const;
    bool operator!=(const vec2_t &o) const;
};

}

#endif
