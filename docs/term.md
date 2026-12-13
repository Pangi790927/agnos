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
    term_signal.h   -- turns process signals into events
- main runs the loop: create session, await an event, dispatch on its type.
- The session owns lifecycle: create_session sets up raw mode, mouse reporting and the screen;
  session teardown restores them.
- get_mouse_event(const event_p &) returns the mouse view (or nullptr); draw_char(drawing_state_t *,
  point_t, char, uint32_t fg, uint32_t bg) draws one character.
- drawing_state(session) returns a borrowed drawing handle; the session owns its lifetime.
- Components expose init/shutdown/wait to term.cpp and hide their platform state behind opaque
  handles; term.h aggregates the component headers for main.
- Input is raw stdin; term_input parses the VT sequences. Windows input is deferred.
- Keyboard events carry key_e, a codepoint (for KEY_CHAR) and modifier bits; Ctrl+C is
  KEY_CHAR 'c' with the CTRL modifier.
- term_signal owns SIGINT, SIGTERM, SIGHUP and SIGWINCH: stop signals arrive as EVENT_SIGNAL
  (signal_t, carrying which one), SIGWINCH as EVENT_RESIZE; null is only "closed".
- An initial resize event is emitted at startup, so no separate size query is needed.
- wait_event multiplexes input and signal events through a queue in term.cpp.
- Drawing writes immediately for now; a buffer and present() can replace it behind draw_char.
- Windows is deferred; the interfaces stay platform-agnostic.
- The app is single-threaded: every component runs on one co-lib pool.
- Build: src/term/makefile dispatches to linux.makefile or windows.makefile; the output is
  src/term/term. Build artefacts are ignored by .gitignore.

Open
====

- event_t::sz: what it validates and how derived events are constructed.
- Mouse is click-only for now; decide whether press/release/move/wheel and modifiers are needed
  before implementing.
- Failure semantics of init_input, init_drawing, init_signals and create_session (nullptr?).
- Windows: colib lacks async console input and console modes; windows.makefile is an untested
  skeleton. A TODO for when Windows work starts.

Next
====

Stage 1, making it run:
- co::task entry point on a co-lib pool (main cannot be a coroutine);
- session with RAII teardown;
- Unix term_signal with signalfd;
- init_input / init_drawing (raw mode, mouse reporting, alternate screen);
- the wait_event queue over input and signal sources;
- feature folders with READMEs and private headers;
- run.sh.
