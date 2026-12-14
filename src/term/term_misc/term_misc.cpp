#include "term_misc.h"

namespace term
{

vec2_t vec2_t::operator+(const vec2_t &o) const
{
    return vec2_t{x + o.x, y + o.y};
}

vec2_t vec2_t::operator-(const vec2_t &o) const
{
    return vec2_t{x - o.x, y - o.y};
}

vec2_t &vec2_t::operator+=(const vec2_t &o)
{
    x += o.x;
    y += o.y;
    return *this;
}

vec2_t &vec2_t::operator-=(const vec2_t &o)
{
    x -= o.x;
    y -= o.y;
    return *this;
}

bool vec2_t::operator==(const vec2_t &o) const
{
    return x == o.x && y == o.y;
}

bool vec2_t::operator!=(const vec2_t &o) const
{
    return !(*this == o);
}

}
