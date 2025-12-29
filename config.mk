
CC				:= cc
LIBS			:= # no deps
CFLAGS			:= -Wall -Werror
OPTIMIZATIONS	:= -O3 -march=native

ifeq ($(DEBUG),1)
# also runtime and debug info
CFLAGS += -DDEBUG -ggdb -fsanitize=address -fPIE -O0 -D_FORTIFY_SOURCE=2
else
# only compile time checks
CFLAGS 			:= ${OPTIMIZATIONS} -D_FORTIFY_SOURCE
endif
