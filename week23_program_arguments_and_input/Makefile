# Week 23 — Program Arguments and Input
# Notes: https://sercankulcu.github.io/files/c/Week_23_Program_Arguments_and_Input.html

CC      ?= cc
CFLAGS  ?= -std=c17 -Wall -Wextra -Wpedantic -g
LDLIBS  ?=

BINS := args scale

all: $(BINS)

args: args.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

scale: scale.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

run: all
	./args one two three

clean:
	rm -f $(BINS) *.o *.exe

.PHONY: all run clean
