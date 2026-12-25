#include "sim.h"

enum { MAX_FRAMES = 8, MAX_REFS = 50 };
enum policy { FIFO, LRU, OPT };

static int next_use(const int refs[], int n, int start, int page)
{
    for (int i = start; i < n; ++i)
        if (refs[i] == page)
            return i;
    return n;  /* This page is never used again. */
}

static void replace(enum policy policy, int slots, const int refs[], int n)
{
    const char *names[] = {"FIFO", "LRU", "Optimal"};
    int frame[MAX_FRAMES], stamp[MAX_FRAMES];
    int used = 0, faults = 0;

    printf("\n%s\n  Step  Page  Frames", names[policy]);
    puts(" (in slot order)");
    for (int i = 0; i < n; ++i) {
        int pos = 0, victim = -1;
        while (pos < used && frame[pos] != refs[i])
            ++pos;
        bool hit = pos < used;
        if (!hit) {
            ++faults;
            if (used < slots) {
                ++used;
            } else {
                pos = 0;
                for (int j = 1; j < slots; ++j) {
                    if (policy == OPT) {
                        if (next_use(refs, n, i + 1, frame[j]) >
                            next_use(refs, n, i + 1, frame[pos]))
                            pos = j;
                    } else if (stamp[j] < stamp[pos]) {
                        pos = j;
                    }
                }
                victim = frame[pos];
            }
            frame[pos] = refs[i];
        }
        /* FIFO keeps the load time, LRU refreshes the time on every hit. */
        if (!hit || policy == LRU)
            stamp[pos] = i;
        printf("  %4d  %4d  [", i + 1, refs[i]);
        for (int j = 0; j < slots; ++j) {
            if (j < used)
                printf(" %2d", frame[j]);
            else
                printf("  -");
        }
        printf(" ]  %s", hit ? "hit" : "fault");
        if (victim != -1)
            printf(" (evict %d)", victim);
        putchar('\n');
    }
    int hits = n - faults;
    printf("  %s: %d fault%s | %d hit%s | %.1f%% hit rate\n", names[policy],
           faults, faults == 1 ? "" : "s", hits, hits == 1 ? "" : "s",
           100.0 * hits / n);
}

void pages(void)
{
    int slots = number("Frames (1-8)", 1, MAX_FRAMES, "3");
    int refs[MAX_REFS];
    int n = numbers("Page references (0-99, up to 50)", refs, 1, MAX_REFS,
                    0, 99, "1 2 3 4 1 2 5 1 2 3 4 5");
    replace(FIFO, slots, refs, n);
    replace(LRU, slots, refs, n);
    replace(OPT, slots, refs, n);
}

/* Build and run from the project folder: make && ./os-sim pages */
