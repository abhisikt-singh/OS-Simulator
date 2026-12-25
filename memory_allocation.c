#include "sim.h"

enum { LIMIT = 12 };
enum fit { FIRST, BEST, WORST };

static void allocate(enum fit policy, const int holes[], int n,
                     const int requests[], int m)
{
    const char *names[] = {"First fit", "Best fit", "Worst fit"};
    int space[LIMIT], placed = 0, total = 0;
    for (int i = 0; i < n; ++i) {
        space[i] = holes[i];
        total += space[i];
    }

    printf("\n%s\n", names[policy]);
    for (int i = 0; i < m; ++i) {
        int size = requests[i], pick = -1;
        for (int j = 0; j < n; ++j) {
            if (space[j] < size)
                continue;
            if (pick == -1 || (policy == BEST && space[j] < space[pick]) ||
                              (policy == WORST && space[j] > space[pick]))
                pick = j;
            if (policy == FIRST)
                break;
        }
        printf("  P%-2d %5d KiB -> ", i + 1, size);
        if (pick == -1) {
            puts(total >= size ? "Blocked by external fragmentation"
                               : "Insufficient total space");
            continue;
        }
        /* A split hole stays available for later requests. */
        space[pick] -= size;
        total -= size;
        ++placed;
        printf("H%d (%d KiB left)\n", pick + 1, space[pick]);
    }
    printf("  Placed %d/%d | free %d KiB | remaining holes:", placed, m, total);
    for (int i = 0; i < n; ++i)
        printf(" %d", space[i]);
    putchar('\n');
}

void memory(void)
{
    int holes[LIMIT], requests[LIMIT];
    int n = numbers("Free holes in KiB (up to 12)", holes, 1, LIMIT,
                    1, 99999, "100 500 200 300 600");
    int m = numbers("Requests in KiB (up to 12)", requests, 1, LIMIT,
                    1, 99999, "212 417 112 426");
    allocate(FIRST, holes, n, requests, m);
    allocate(BEST, holes, n, requests, m);
    allocate(WORST, holes, n, requests, m);
}

/* Build and run from the project folder: make && ./os-sim memory */
