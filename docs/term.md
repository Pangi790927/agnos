TERM
====

src/term is an app: it owns main, produces its own binary, and serves the user through the
terminal. It is built step by step, interface first, as described in docs/WORKFLOW.md.

Decided
=======

App structure
-------------

- event_t is internal to the app.
- main creates a session (term::create_session) and passes it to wait_event. The session holds
  its private state opaquely (std::shared_ptr<void>).
- The app is split into components:
    term_base.h     -- base types every component uses: event_e, event_t, event_p
    term.h          -- the app seam: session_t, create_session, wait_event
    term_input.h    -- turns terminal input into events
    term_drawing.h  -- draws into the terminal and reports its size
    term_misc.h     -- small shared helpers (geometry, ...)
    term_signal.h   -- turns process signals into events
- main runs the loop: create session, await an event, dispatch on its type.
- Components expose init/shutdown/wait to term.cpp and hide their platform state behind opaque
  handles; term.h aggregates the component headers for main.
- drawing_state(session) returns a borrowed drawing handle; the session owns its lifetime.

Events and input
----------------

- Input is raw stdin; term_input parses the VT sequences.
- Keyboard events carry key_e, a codepoint (for KEY_CHAR) and modifier bits; Ctrl+C is
  KEY_CHAR 'c' with the CTRL modifier.
- term_signal reports every signal as EVENT_SIGNAL (signal_t, carrying which one).
- term.cpp turns SIGNAL_WINCH into EVENT_RESIZE using term_drawing's terminal_size; it also
  emits the initial resize at startup, so no separate size query is needed.
- wait_event multiplexes input and signal events through a queue in term.cpp.

Rendering and geometry
----------------------

- get_mouse_event(const event_p &) returns the mouse view (or nullptr); draw_char(drawing_state_t *,
  vec2_t, char, uint32_t fg, uint32_t bg) draws one character.
- Geometry is one vec2_t used for both positions and sizes; terminal_size returns it with
  x as cols and y as rows.
- Drawing writes immediately for now; a buffer and present() can replace it behind draw_char.
- The demo draws 'a' at the clicked cell; the app exits on Ctrl+C or a stop signal.

Lifecycle and platform
----------------------

- The session owns lifecycle: create_session sets up raw mode, mouse reporting and the screen;
  session teardown restores them.
- The app is single-threaded: every component runs on one co-lib pool.
- Windows is deferred; the interfaces stay platform-agnostic.

Build
-----

- src/term/makefile dispatches to linux.makefile or windows.makefile; the output is
  src/term/build/term. Build artefacts are ignored by .gitignore.

Open
====

- event_t::sz: what it validates and how derived events are constructed.
- Mouse is click-only for now; decide whether press/release/move/wheel and modifiers are needed
  before implementing.
- Failure semantics of init_input, init_drawing, init_signals and create_session (nullptr?).
- Windows: colib lacks async console input and console modes; windows.makefile is an untested
  skeleton. A TODO for when Windows work starts.
- Other Unixes (macOS): the signal layer uses signalfd, which is Linux-only.

Implemented
===========

- Linux path: raw stdin and the VT parser, ANSI drawing, signalfd, one co-lib pool, RAII
  teardown, the wait_event queue over input and signal sources.
- make (or run.sh) builds src/term/build/term. Verified under a pty: quit, click, Ctrl+C and
  SIGTERM all exit cleanly and restore the terminal.
- Windows is not implemented.

Next
====

- Windows console layer in colib, then term_input_windows.cpp / term_signal_windows.cpp.
- Decide the Open items before growing the drawing API.
- Add automated tests; verification is currently manual under a pty.
