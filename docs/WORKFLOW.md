WORKFLOW
========

Working agreements between the user and the agent. Hard rules live in AGENTS.md; this file
describes how work is conducted and where details are recorded.

Interface first
===============

Interfaces are discussed and agreed before implementation. An interface is agreed only when
both sides say it makes sense. Work proceeds in small steps: one app at a time, and within it
one component at a time; the agent does not batch ahead.

The user edits headers turn by turn and explicitly grants the agent turns to write. Until such
a turn is given, the agent writes no code and no headers.

Questions
=========

Contradictions, missing features, and interface changes are surfaced as questions before
acting. A suggestion from the agent is a proposal until the user approves it.

Recording
=========

When new information about how to work appears, the agent proposes the exact lines to record
here. Hard rules belong in AGENTS.md. Term design decisions belong in docs/term.md. New files
get an entry in the AGENTS.md Index, the only section the agent may edit.

The user may change files between turns; re-read before relying on earlier state.

Terms
=====

app       -- the thing that produces a binary; src/term is one.
component -- a part of an app; term_input is one.
feature   -- synonym for component.

Turns
=====

When given a turn to write, change only the items listed. Report adjacent issues as notes
instead of fixing them unasked.

A question is answered, not implemented. An analysis ends with a recommendation and leaves the
decision to the user.

Keep replies short; the user asks for depth when they want it. When the user numbers or letters
their points, answer them in the same order.