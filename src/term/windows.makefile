# Windows build. Untested as of 2026-12-13: colib still lacks async console input, so the
# platform sources this picks up do not exist yet.
BUILD     := build
NAME      := ${BUILD}/term.exe

CXX       := cl
CXX_FLAGS := /EHs /await:strict /std:c++20 /Zi /MD /Zc:preprocessor /O2

UTILS     ?= $(HOME)/workspace/utils
COLIB     ?= $(HOME)/workspace/co-lib

INCLUDES  := /I. /I${UTILS} /I${COLIB}

# Platform-specific sources live beside their component: *_windows.cpp here, *_linux.cpp
# excluded.
SRCS      := $(filter-out %_linux.cpp, $(wildcard *.cpp */*.cpp))
OBJS      := $(SRCS:.cpp=.obj)

LIBS      :=

all: ${NAME}

${NAME}: ${OBJS}
	@mkdir -p ${BUILD}
	${CXX} ${CXX_FLAGS} ${OBJS} ${LIBS} /Fe:$@

%.obj: %.cpp
	${CXX} /c ${CXX_FLAGS} ${INCLUDES} $< /Fo$@

clean:
	rm -rf ${BUILD}
	rm -f ${OBJS}

.PHONY: all clean
