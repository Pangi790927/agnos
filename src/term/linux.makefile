BUILD     := build
NAME      := ${BUILD}/term

CXX       := g++
CXX_FLAGS := -std=c++2a -O3 -g -Wno-format-security

UTILS     ?= $(HOME)/workspace/utils
COLIB     ?= $(HOME)/workspace/co-lib

INCLUDES  := -I. -I${UTILS} -I${COLIB}

# Platform-specific sources live beside their component: *_linux.cpp here, *_windows.cpp
# when the Windows build starts.
SRCS      := $(filter-out %_windows.cpp, $(wildcard *.cpp */*.cpp))
OBJS      := $(SRCS:.cpp=.o)
DEPS      := $(OBJS:.o=.d)

LIBS      := -lpthread -ldl

all: ${NAME}

${NAME}: ${OBJS}
	@mkdir -p ${BUILD}
	${CXX} ${CXX_FLAGS} ${OBJS} ${LIBS} -o $@

%.o: %.cpp
	${CXX} -c ${CXX_FLAGS} -MMD -MP ${INCLUDES} $< -o $@

-include ${DEPS}

clean:
	rm -rf ${BUILD}
	rm -f ${OBJS} ${DEPS}

.PHONY: all clean
