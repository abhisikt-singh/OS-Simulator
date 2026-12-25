#include "sim.h"

enum { CAPACITY = 10, MAX_STEPS = 50 };

void buffer(void)
{
    int q[CAPACITY], actions[MAX_STEPS], head = 0, size = 0;
    int made = 0, taken = 0, blocked = 0;
    int capacity = number("Buffer size (1-10)", 1, CAPACITY, "3");
    int n = numbers("Attempts (1 produce, 0 consume, up to 50)", actions,
                    1, MAX_STEPS, 0, 1, "0 1 1 1 1 0 0 1 0 0");

    puts("  Each step is one attempt. A blocked operation must be retried.");
    puts("  Step  Operation          Empty  Full   Queue (oldest first)");
    for (int i = 0; i < n; ++i) {
        printf("  %4d  ", i + 1);
        if (actions[i] == 1 && size == capacity) {
            printf("Producer blocked ");
            ++blocked;
        } else if (actions[i] == 0 && size == 0) {
            printf("Consumer blocked ");
            ++blocked;
        } else if (actions[i] == 1) {
            int tail = (head + size) % capacity;
            q[tail] = ++made;
            ++size;
            printf("Produce item %-3d ", made);
        } else {
            printf("Consume item %-3d ", q[head]);
            head = (head + 1) % capacity;
            --size;
            ++taken;
        }
        printf("%6d %5d   [", capacity - size, size);
        for (int j = 0; j < size; ++j)
            printf("%s%d", j ? " " : "", q[(head + j) % capacity]);
        puts("]");
    }
    printf("  Produced %d | consumed %d | queued %d | blocked attempts %d\n",
           made, taken, size, blocked);
}

/* Build and run from the project folder: make && ./os-sim buffer */
