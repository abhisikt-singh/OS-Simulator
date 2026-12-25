CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
SOURCES = main.c cpu_scheduling.c memory_allocation.c deadlock_prevention.c producer_consumer.c page_replacement.c

os-sim: $(SOURCES) sim.h
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

.PHONY: demo test clean
demo: os-sim
	./os-sim demo

test: os-sim
	sh test.sh

clean:
	rm -f os-sim
