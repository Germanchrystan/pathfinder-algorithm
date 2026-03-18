CXX = gcc
CFLAGS = # -Wall -Wextra -Werror -MMD -MP
COMPILER_CALL = $(CXX) $(CFLAGS)
LDFLAGS = -lraylib

CSOURCES = $(wildcard *.c) # Get all .c files in the current directory
COBJS = $(patsubst %.c, %.o, $(CSOURCES))

all: pathfinding

pathfinding: $(COBJS)
	$(COMPILER_CALL) -o pathfinding $(COBJS) $(LDFLAGS)
	rm -f $(COBJS)

%.o: %.c
	$(COMPILER_CALL) -c $< -o $@

clean:
	rm -f $(COBJS)

run:
	./pathfinding