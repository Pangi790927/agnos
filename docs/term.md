TERM
====

src/term is an app: it owns main, produces its own binary, and serves the user through the
terminal. It is built step by step, interface first, as described in docs/WORKFLOW.md.

Decided
=======

- event_t is internal to the app;
- main creates a session (term::create_session) and passes it to the event loop
  (term::wait_event). The session holds its private state opaquely (std::shared_ptr<void>).
- The app is split into components:
    term_base.h     -- base types every component uses: event_e, event_t, event_p
    term.h          -- the app seam: session_t, create_session, wait_event
    term_input.h    -- turns terminal input into events
    term_drawing.h  -- draws into the terminal
    term_misc.h     -- small shared helpers (geometry, ...)
- main runs the loop: create session, await an event, dispatch on its type.
- The session owns lifecycle: create_session sets up raw mode, mouse reporting and the screen;
  session teardown restores them.
- get_mouse_event(const event_p &) returns the mouse view (or nullptr); draw_char(point_t,
  char, uint32_t fg, uint32_t bg) draws one character.

Open
====

- Input source: raw stdin with our own VT parser, or a TUI library. Neither utils/ nor
  co-lib/ contains terminal input code.
- Drawing: write immediately per call, or queue and flush with a present step.
- event_t::sz: what it validates and how derived events are constructed.
- Keyboard: in scope for term_input, or mouse only for now.
- main cannot be a coroutine; the loop needs a co::task entry point scheduled on a co-lib pool.
- term.h declares create_session as term::create_session inside namespace term, which C++ rejects.
