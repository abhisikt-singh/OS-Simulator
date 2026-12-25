#include "sim.h"

enum { LIMIT = 12 };
enum policy { FCFS, SJF, RR };

/* Stable sorting keeps the input order when two processes arrive together. */
static void sort_arrivals(int order[], const int arrival[], int n)
{
    for (int i = 0; i < n; ++i) {
        int j = i;
        while (j > 0 && arrival[order[j - 1]] > arrival[i]) {
            order[j] = order[j - 1];
            --j;
        }
        order[j] = i;
    }
}

static void schedule(enum policy policy, int n, const int arrival[],
                     const int burst[], int quantum)
{
    const char *names[] = {"FCFS", "SJF (non-preemptive)", "Round Robin"};
    int order[LIMIT], left[LIMIT], ready[LIMIT], finish[LIMIT], first[LIMIT];
    int time = 0, next = 0, count = 0;

    sort_arrivals(order, arrival, n);
    for (int i = 0; i < n; ++i)
        left[i] = burst[i];

    printf("\n%s\n", names[policy]);
    while (next < n || count > 0) {
        if (count == 0) {
            int start = arrival[order[next]];
            if (time < start)
                printf("  %3d -> %3d  Idle\n", time, start);
            time = start;
            while (next < n && arrival[order[next]] <= time)
                ready[count++] = order[next++];
        }

        /* FCFS and Round Robin use the head. SJF picks the shortest ready job. */
        int pick = 0;
        if (policy == SJF) {
            for (int i = 1; i < count; ++i)
                if (left[ready[i]] < left[ready[pick]])
                    pick = i;
        }
        int p = ready[pick];
        --count;
        for (int i = pick; i < count; ++i)
            ready[i] = ready[i + 1];

        if (left[p] == burst[p])
            first[p] = time;
        int duration = left[p];
        if (policy == RR && duration > quantum)
            duration = quantum;
        printf("  %3d -> %3d  P%d\n", time, time + duration, p + 1);
        time += duration;
        left[p] -= duration;

        /* Arrivals at the end of a slice enter before the preempted job. */
        while (next < n && arrival[order[next]] <= time)
            ready[count++] = order[next++];
        if (left[p] > 0)
            ready[count++] = p;
        else
            finish[p] = time;
    }

    int sum_wait = 0, sum_turn = 0, sum_response = 0;
    puts("  PID   Arrival   Burst   Finish   Turnaround   Wait   Response");
    for (int i = 0; i < n; ++i) {
        int turn = finish[i] - arrival[i];
        int wait = turn - burst[i];
        int response = first[i] - arrival[i];
        printf("  P%-2d %9d %7d %8d %12d %6d %10d\n",
               i + 1, arrival[i], burst[i], finish[i], turn, wait, response);
        sum_wait += wait;
        sum_turn += turn;
        sum_response += response;
    }
    printf("  Mean wait %.2f | turnaround %.2f | response %.2f\n",
           (double)sum_wait / n, (double)sum_turn / n, (double)sum_response / n);
}

void cpu(void)
{
    int arrival[LIMIT], burst[LIMIT];
    int n = numbers("Arrival times (0-999, up to 12)", arrival, 1, LIMIT,
                    0, 999, "0 1 2 4");
    numbers("Burst times (1-50, one per process)", burst, n, n,
            1, 50, n == 4 ? "5 3 1 2" : NULL);
    int q = number("Round Robin time quantum (1-50)", 1, 50, "2");
    schedule(FCFS, n, arrival, burst, q);
    schedule(SJF, n, arrival, burst, q);
    schedule(RR, n, arrival, burst, q);
}

/* Build and run from the project folder: make && ./os-sim cpu */
