Agnos
=====

Agnos is a coding agent: a terminal app you talk to that acts through tools, using models behind its
gateway. This file is an entry point for coding agents, explaining what the project's customs are
and how the project should behave. This file also provides the most authoritative rules and
description of the project.

Customs
=======

This file is **ONLY** modified by me. (except the index category)
Git structure is **ONLY** modified by me, you are allowed to read, but not to modify.

The general way work will be done in this project is that we will focus on one isolated component at
a time. It is very important that the structure of the project is kept clean and clear, meaning
that I expect changes to be localized and component glue being kept on the small side. I also
expect the agent to ask me for any change to interfaces that would benefit the project, but not to
start adding features by itself.

I expect questions regarding any contradictions, this is very important, contradictions lead to
a degradation in the project's quality and I can't have that.

I also expect questions regarding features and things that I did not ask for, if you feel that
something is needed and I did not specify it, ask for it.

Only fixes that prove themselves to solve the problem are accepted, if you can't prove that it
resolves the problem then it is not a fix and it shouldn't be added.

Only I add root level files and folders and I expect generally the structure to be kept.

If a future self would need to remember some rule, maybe ask me if said rule/indication should be
recorded, providing the rule/indication to me.

Structure
=========
"src/" is split into a common directory, holding interfaces between apps at that level and
the apps themselves. Each app resides in its own folder under src/ and has its own
makefile. Going deeper into the source tree, folders will be used to split features. As an imaginary
example, src/app1 would look like:

src/
    common/                         -- common to all the apps
    app1/
        common/                     -- common inside this particular component
        feature1.h                  -- a feature always has a header
        feature1/                   -- a feature has a folder named after it
            README.md               -- the folder contains a readme
            priv_feature1.h         -- a private header that is used by the .cpp files
            priv_feature1_aux.h     -- one or more auxiliary header files (example ...types.h)
            feature1.cpp            -- one main .cpp file
            feature1_obj1.cpp       -- one or more additional .cpp files
            feature1_obj2.cpp       -- obj1 and obj2 are examples
        feature2.h
        feature2/
            ...
        makefile                    -- one makefile per app
        run.sh                      -- each app (if applicable) is run by this script

docs/                               -- we keep documentation regarding the project in here
data/                               -- data
tests/                              -- testing diverse parts of the project goes in here

Coding
======

1. Max 100 characters wide and 500 lines files.
2. Main utilitaries are co-lib and utils, those can be found in ~/workspace/utils and in
~/workspace/co-lib

Index
=====

A glossary of the project. Max 2 lines of description per file.

1. AGENTS.md -- this file
2. README.md -- project overview and goals
3. LICENSE -- MIT license
4. .gitignore -- files excluded from version control
5. docs/ -- documentation about the project
6. data/ -- data used by the project
7. tests/ -- tests covering the project's parts
8. src/ -- all source code, one folder per app
9. src/common/ -- interfaces shared between apps
10. src/term/ -- terminal app; see docs/term.md
11. docs/WORKFLOW.md -- how the user and the agent work together
12. docs/term.md -- term app design, decided interfaces, and open questions
13. src/term/makefile -- build dispatch (linux/windows)
14. src/term/linux.makefile -- Linux build
15. src/term/windows.makefile -- Windows build (untested)
16. src/term/run.sh -- builds and runs the term app
