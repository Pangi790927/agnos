#ifndef TERM_MISC_H
#define TERM_MISC_H

/* Diverse miscellaneous utilities for use inside the terminal */

namespace term
{

struct point_t {
    int x, y;

    point_t operator+(const point_t &o) const;
    point_t operator-(const point_t &o) const;
    point_t &operator+=(const point_t &o);
    point_t &operator-=(const point_t &o);

    bool operator==(const point_t &o) const;
    bool operator!=(const point_t &o) const;
};

}

#endif
