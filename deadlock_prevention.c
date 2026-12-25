#include "sim.h"

enum { LIMIT = 8 };

/* Each process needs two neighboring resources. Give each unfinished process
   one turn per round. The only difference between the runs is lock order. */
static void simulate(int n, bool ordered)
{
    int owner[LIMIT], first[LIMIT], second[LIMIT], held[LIMIT] = {0};
    int finished = 0;
    for (int i = 0; i < n; ++i) {
        owner[i] = -1;
        int a = i, b = (i + 1) % n;
        first[i] = ordered && a > b ? b : a;
        second[i] = ordered && a > b ? a : b;
    }

    puts(ordered ? "\nOrdered requests (lower resource number first)"
                 : "\nCircular requests (own resource first)");
    for (int round = 1; finished < n; ++round) {
        bool progress = false;
        printf("  Round %d\n", round);
        for (int p = 0; p < n; ++p) {
            if (held[p] == 2)
                continue;
            int r = held[p] == 0 ? first[p] : second[p];
            if (owner[r] != -1) {
                printf("    P%d waits for R%d held by P%d\n", p + 1, r + 1,
                       owner[r] + 1);
                continue;
            }
            progress = true;
            owner[r] = p;
            printf("    P%d takes R%d", p + 1, r + 1);
            if (++held[p] == 2) {
                owner[first[p]] = owner[second[p]] = -1;
                ++finished;
                printf(", finishes and releases both");
            }
            putchar('\n');
        }
        if (!progress) {
            puts("  Deadlock: every unfinished process is waiting.");
            return;
        }
    }
    printf("  Completed %d/%d processes. No circular wait.\n", finished, n);
}

void deadlock(void)
{
    int n = number("Number of processes and resources (2-8)", 2, LIMIT, "3");
    simulate(n, false);
    simulate(n, true);
}

/* Build and run from the project folder: make && ./os-sim deadlock */
