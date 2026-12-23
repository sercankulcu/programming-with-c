# Week 04 — Data Representation
# Notes: https://sercankulcu.github.io/files/c/Week_04_Data_Representation.html

CC      ?= cc
CFLAGS  ?= -std=c17 -Wall -Wextra -Wpedantic -g
LDLIBS  ?=

BINS := bits sum

all: $(BINS)

bits: bits.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

sum: sum.c
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

run: all
	./bits

clean:
	rm -f $(BINS) *.o *.exe

.PHONY: all run clean
