CC      ?= gcc
CFLAGS  ?= -std=gnu99 -Wall -Wextra -O2 -Isrc
LDFLAGS ?= -lm

SRC := src/main.c src/expr.c src/numeric.c src/matrix.c src/stats.c src/agent.c
OBJ := $(SRC:.c=.o)
BIN := ara317

.PHONY: all clean test run

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

%.o: %.c src/ara317.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(BIN) tests/test_main
	./tests/test_main

tests/test_main: tests/test_main.c src/expr.c src/numeric.c src/matrix.c src/stats.c src/agent.c
	$(CC) $(CFLAGS) -o $@ tests/test_main.c src/expr.c src/numeric.c src/matrix.c src/stats.c src/agent.c $(LDFLAGS)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJ) $(BIN) tests/test_main
