# Week 42 — Reading Excellent C
# Notes: https://sercankulcu.github.io/files/c/Week_42_Reading_Excellent_C.html

CC      ?= cc
CFLAGS  ?= -std=c17 -Wall -Wextra -Wpedantic -g
LDLIBS  ?=

BINS := bench

all: $(BINS)

# -O2 to measure optimized code; -fno-builtin so the compiler cannot turn
# naive_strlen's loop into a call to the library strlen (Clang does at -O2).
bench: bench.c
	$(CC) $(CFLAGS) -O2 -fno-builtin $^ -o $@ $(LDLIBS)

run: all
	./bench

clean:
	rm -f $(BINS) *.o *.exe

.PHONY: all run clean
