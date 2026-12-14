#include "priv_term_input.h"

#include <cstdio>
#include <cstring>

#include "co_utils.h"

namespace term
{

static const char *const SEQ_UP = "\x1b[A";
static const char *const SEQ_DOWN = "\x1b[B";
static const char *const SEQ_RIGHT = "\x1b[C";
static const char *const SEQ_LEFT = "\x1b[D";

struct seq_t {
    const char *bytes;
    key_e key;
};

static const seq_t SEQUENCES[] = {
    {SEQ_UP, KEY_UP},
    {SEQ_DOWN, KEY_DOWN},
    {SEQ_RIGHT, KEY_RIGHT},
    {SEQ_LEFT, KEY_LEFT},
    {"\x1b[H", KEY_HOME},
    {"\x1b[F", KEY_END},
    {"\x1b[1~", KEY_HOME},
    {"\x1b[2~", KEY_INSERT},
    {"\x1b[3~", KEY_DELETE},
    {"\x1b[4~", KEY_END},
    {"\x1b[5~", KEY_PAGE_UP},
    {"\x1b[6~", KEY_PAGE_DOWN},
    {"\x1bOP", KEY_F1},
    {"\x1bOQ", KEY_F2},
    {"\x1bOR", KEY_F3},
    {"\x1bOS", KEY_F4},
    {"\x1b[15~", KEY_F5},
    {"\x1b[17~", KEY_F6},
    {"\x1b[18~", KEY_F7},
    {"\x1b[19~", KEY_F8},
    {"\x1b[20~", KEY_F9},
    {"\x1b[21~", KEY_F10},
    {"\x1b[23~", KEY_F11},
    {"\x1b[24~", KEY_F12},
};

static void push(input_state_t *s, event_p ev)
{
    s->queue.push_back(std::move(ev));
}

static void push_key(input_state_t *s, key_e key, uint32_t ch, uint8_t mods)
{
    auto ev = std::make_shared<key_t>();
    ev->sz = sizeof(key_t);
    ev->type = EVENT_KEY;
    ev->key = key;
    ev->ch = ch;
    ev->mods = mods;
    push(s, ev);
}

static void push_mouse(input_state_t *s, vec2_t pos)
{
    auto ev = std::make_shared<mouse_t>();
    ev->sz = sizeof(mouse_t);
    ev->type = EVENT_MOUSE;
    ev->mouse_type = MOUSE_CLICK;
    ev->pos = pos;
    push(s, ev);
}

static bool parse_utf8(input_state_t *s, unsigned char lead)
{
    size_t need = 0;
    uint32_t cp = 0;

    if ((lead & 0xe0) == 0xc0) {
        need = 2;
        cp = lead & 0x1f;
    } else if ((lead & 0xf0) == 0xe0) {
        need = 3;
        cp = lead & 0x0f;
    } else if ((lead & 0xf8) == 0xf0) {
        need = 4;
        cp = lead & 0x07;
    } else {
        s->pending.erase(0, 1);
        return true;
    }

    if (s->pending.size() < need)
        return false;

    for (size_t i = 1; i < need; i++) {
        if ((static_cast<unsigned char>(s->pending[i]) & 0xc0) != 0x80) {
            s->pending.erase(0, 1);
            return true;
        }
        cp = (cp << 6) | (static_cast<unsigned char>(s->pending[i]) & 0x3f);
    }

    s->pending.erase(0, need);
    push_key(s, KEY_CHAR, cp, 0);
    return true;
}

static bool parse_mouse(input_state_t *s)
{
    size_t end = s->pending.find_first_of("Mm", 3);
    if (end == std::string::npos)
        return false;

    int b = 0, x = 0, y = 0;
    if (std::sscanf(s->pending.c_str() + 3, "%d;%d;%d", &b, &x, &y) != 3) {
        s->pending.erase(0, 1);
        push_key(s, KEY_ESCAPE, 0, 0);
        return true;
    }

    bool motion = (b & 32) != 0;
    bool wheel = (b & 64) != 0;
    bool left = (b & 3) == 0;
    bool press = s->pending[end] == 'M';

    if (press && !motion && !wheel && left)
        push_mouse(s, vec2_t{x - 1, y - 1});

    s->pending.erase(0, end + 1);
    return true;
}

static bool parse_escape(input_state_t *s)
{
    std::string &p = s->pending;

    if (p.size() == 1) {
        p.erase(0, 1);
        push_key(s, KEY_ESCAPE, 0, 0);
        return true;
    }

    if (p[1] == '[' && p.size() >= 3 && p[2] == '<')
        return parse_mouse(s);

    for (const seq_t &seq : SEQUENCES) {
        size_t len = std::strlen(seq.bytes);

        if (p.size() >= len && p.compare(0, len, seq.bytes) == 0) {
            p.erase(0, len);
            push_key(s, seq.key, 0, 0);
            return true;
        }

        if (p.size() < len && std::strncmp(seq.bytes, p.c_str(), p.size()) == 0)
            return false;
    }

    if (p[1] == '[' || p[1] == 'O') {
        for (size_t i = 2; i < p.size(); i++) {
            unsigned char c = static_cast<unsigned char>(p[i]);
            if (c >= 0x40 && c <= 0x7e) {
                p.erase(0, i + 1);
                return true;
            }
        }
        return false;
    }

    if (static_cast<unsigned char>(p[1]) < 0x80) {
        uint32_t ch = static_cast<unsigned char>(p[1]);
        p.erase(0, 2);
        push_key(s, KEY_CHAR, ch, KEY_MOD_ALT);
        return true;
    }

    return false;
}

static bool parse_one(input_state_t *s)
{
    std::string &p = s->pending;

    if (p.empty())
        return false;

    unsigned char c = static_cast<unsigned char>(p[0]);

    if (c == 0x1b)
        return parse_escape(s);

    if (c == 0x03) {
        p.erase(0, 1);
        push_key(s, KEY_CHAR, 'c', KEY_MOD_CTRL);
        return true;
    }

    if (c == '\r' || c == '\n') {
        p.erase(0, 1);
        push_key(s, KEY_ENTER, 0, 0);
        return true;
    }

    if (c == '\t') {
        p.erase(0, 1);
        push_key(s, KEY_TAB, 0, 0);
        return true;
    }

    if (c == 0x7f || c == 0x08) {
        p.erase(0, 1);
        push_key(s, KEY_BACKSPACE, 0, 0);
        return true;
    }

    if (c >= 0x01 && c <= 0x1a) {
        p.erase(0, 1);
        push_key(s, KEY_CHAR, 'a' + (c - 1), KEY_MOD_CTRL);
        return true;
    }

    if (c < 0x20) {
        p.erase(0, 1);
        return true;
    }

    if (c < 0x80) {
        p.erase(0, 1);
        push_key(s, KEY_CHAR, c, 0);
        return true;
    }

    return parse_utf8(s, c);
}

void parse_input(input_state_t *s)
{
    while (parse_one(s))
        ;
}

co::task<event_p> wait_input(input_state_p s)
{
    if (!s)
        co_return event_p{};

    char buf[256];

    while (s->queue.empty()) {
        ssize_t n = co_await co::read(s->fd, buf, sizeof(buf));
        if (n <= 0)
            co_return event_p{};

        s->pending.append(buf, static_cast<size_t>(n));
        parse_input(s.get());
    }

    event_p ev = s->queue.front();
    s->queue.pop_front();
    co_return ev;
}

const key_t *get_key_event(const event_p &ev)
{
    if (!ev || ev->type != EVENT_KEY || ev->sz != sizeof(key_t))
        return nullptr;

    return static_cast<const key_t *>(ev.get());
}

const mouse_t *get_mouse_event(const event_p &ev)
{
    if (!ev || ev->type != EVENT_MOUSE || ev->sz != sizeof(mouse_t))
        return nullptr;

    return static_cast<const mouse_t *>(ev.get());
}

}
