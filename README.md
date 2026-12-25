# OS-Simulator

Compare operating system algorithms on the same input and follow each decision in the terminal. Try a built-in example, then change one value to see what happens to waiting time, free memory or page faults.

## Run your first simulation

Open a terminal in the project folder. You need a C11 compiler such as GCC or Clang. With Make installed, run

```sh
make
./os-sim
```

Choose **1** for CPU scheduling. Press **Enter** three times to use the example arrival times, CPU bursts and time quantum. Choose **0** to exit.

To compile without Make and run every example, use

```sh
cc -std=c11 -Wall -Wextra -Wpedantic *.c -o os-sim
./os-sim demo
```

## Choose a topic

Use the interactive menu or run a topic directly. Separate values on the same line with spaces. Press Enter to accept any example shown in brackets.

| Command | What to enter | What to look for |
| --- | --- | --- |
| `./os-sim cpu` | Arrival times, matching burst times, then a quantum | Compare first come first served (FCFS), non-preemptive shortest job first (SJF) and Round Robin. |
| `./os-sim memory` | Free hole sizes, then request sizes in KiB | See which requests first fit, best fit and worst fit can satisfy. |
| `./os-sim deadlock` | A number of processes from 2 to 8 | Follow a circular wait, then see how a shared lock order prevents it. |
| `./os-sim buffer` | Capacity, then a sequence of 1s and 0s | Use 1 to produce and 0 to consume. Watch the queue fill, empty and wrap around. |
| `./os-sim pages` | Frame count, then a page reference string | Compare first in first out (FIFO), least recently used (LRU) and optimal replacement. |

## Worked example · CPU waiting time

Run this example directly from a shell.

```sh
printf '0 1 2 4\n5 3 1 2\n2\n' | ./os-sim cpu
```

The first line gives arrivals for P1 through P4. The second gives their CPU bursts. The last line sets the Round Robin quantum to 2 time units.

| Algorithm | Mean waiting time | Mean turnaround time | Mean response time |
| --- | ---: | ---: | ---: |
| FCFS | 3.75 | 6.50 | 3.75 |
| SJF | 3.00 | 5.75 | 3.00 |
| Round Robin | 4.25 | 7.00 | 1.50 |

Under FCFS, P3 arrives at time 2, starts at 8 and finishes at 9. Its turnaround is 9 − 2 = 7. Subtract the burst of 1 to get a waiting time of 6. Its response time is 8 − 2 = 6.

Round Robin gives P3 its first turn at time 4. P3 now waits only 2 units. Across the whole example, Round Robin has the fastest average first response and SJF has the shortest average wait.

## Try a page replacement experiment

Can adding a frame cause **more** page faults? Run the default reference string with three frames and then four.

```sh
printf '3\n\n' | ./os-sim pages
printf '4\n\n' | ./os-sim pages
```

FIFO goes from 9 faults to 10 on the same 12 references. This counterintuitive result is called **Belady's anomaly**. Compare the frame contents at the seventh reference to see how the two runs diverge.

## How the models work

These are deterministic teaching simulations. They use logical time and represent processes, resources and buffers in memory. They do not spawn threads or change the host operating system.

- [CPU scheduling](cpu_scheduling.c) uses one CPU, one burst per process and zero switching overhead. Arrival ties follow input order. SJF breaks equal burst ties by ready order. Round Robin queues arrivals at a slice boundary before requeuing the interrupted process.
- [Memory allocation](memory_allocation.c) splits a chosen hole and retains its remainder. Equal candidates use the earliest hole. A failed request is skipped. There is no freeing or compaction during the run.
- [Deadlock prevention](deadlock_prevention.c) uses one resource per process in a ring. Each process needs its own resource and the next one, wrapping at the end. A process releases both immediately after acquiring its second. The second run always requests the lower-numbered resource first.
- [Producer and consumer](producer_consumer.c) uses a circular FIFO buffer. Each input is one attempt. A blocked attempt leaves the queue unchanged. Enter the same action again later to retry it. Empty and full counts always add up to the buffer capacity.
- [Page replacement](page_replacement.c) starts with empty frames. FIFO uses load time, LRU uses last access and optimal looks ahead to the farthest next use. The optimal policy is a benchmark that needs the full reference string in advance.

## Test and contribute

```sh
make test
make clean
```

The checks in [test.sh](test.sh) use a POSIX shell and grep. They cover the examples, idle CPU time, arrival ties at quantum boundaries, allocation failures, page zero, blocked operations and invalid inputs. The clean target removes the compiled executable.

For a bug report, include the command, exact input, expected result and actual output. When changing an algorithm, add a small reproducible case to the tests.

## License

MIT. See the LICENSE file in the repository.
