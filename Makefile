CXX = gcc
CFLAGS = -Wall -Wextra -Werror
COMPILER_CALL = $(CXX) $(CFLAGS)
LDFLAGS = -lraylib

CSOURCES = $(wildcard *.c) # Get all .c files in the current directory
COBJS = $(patsubst %.c, %.o, $(CSOURCES))

all: pathfinding

pathfinding: $(COBJS)
	$(COMPILER_CALL) -o pathfinding main.o $(LDFLAGS)
	rm -f $(COBJS)

%.o: %.cpp
	$(COMPILER_CALL) -c $< -o $@

clean:
	rm -f $(COBJS)

run:
	./pathfinding