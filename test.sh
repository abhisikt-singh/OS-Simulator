#!/bin/sh
# Run from the project directory with make test.
set -eu
checks=0
expect() {
    if ! printf '%s\n' "$output" | grep -F -q -- "$1"; then
        printf 'Failed to find "%s" in this run\n%s\n' "$1" "$output" >&2
        exit 1
    fi
    checks=$((checks + 1))
}

output=$(./os-sim demo)
expect 'Mean wait 3.75 | turnaround 6.50 | response 3.75'
expect 'Mean wait 3.00 | turnaround 5.75 | response 3.00'
expect 'Mean wait 4.25 | turnaround 7.00 | response 1.50'
expect 'Placed 3/4 | free 959 KiB | remaining holes: 100 176 200 300 183'
expect 'Placed 4/4 | free 533 KiB | remaining holes: 100 83 88 88 174'
expect 'Placed 3/4 | free 959 KiB | remaining holes: 100 83 200 300 276'
expect 'Blocked by external fragmentation'
expect 'Deadlock: every unfinished process is waiting.'
expect 'Completed 3/3 processes. No circular wait.'
expect 'Produced 4 | consumed 4 | queued 0 | blocked attempts 2'
expect 'FIFO: 9 faults | 3 hits'
expect 'LRU: 10 faults | 2 hits'
expect 'Optimal: 7 faults | 5 hits'

# Out-of-order arrivals and two idle periods.
output=$(printf '6 2\n1 1\n1\n' | ./os-sim cpu)
expect '0 ->   2  Idle'
expect '3 ->   6  Idle'
expect 'Mean wait 0.00 | turnaround 1.00 | response 0.00'

# A new arrival at a quantum boundary runs before the preempted process.
output=$(printf '0 2\n4 1\n2\n' | ./os-sim cpu)
expect '2 ->   3  P2'
expect 'Mean wait 0.50 | turnaround 3.00 | response 0.00'

output=$(printf '30 30\n30 31 30\n' | ./os-sim memory)
expect 'Insufficient total space'
expect 'Placed 2/3 | free 0 KiB'
output=$(printf '8\n' | ./os-sim deadlock)
expect 'Completed 8/8 processes. No circular wait.'
output=$(printf '1\n0 1 1 0 1 0\n' | ./os-sim buffer)
expect 'Produced 2 | consumed 2 | queued 0 | blocked attempts 2'
expect 'Consume item 2'

# With the same references, four frames cause more FIFO faults than three.
output=$(printf '4\n\n' | ./os-sim pages)
expect 'FIFO: 10 faults | 2 hits'
output=$(printf '0\n2\n-1\n0 0 0\n' | ./os-sim pages)
expect 'range 1 to 8'
expect 'range 0 to 99'
expect 'LRU: 1 fault | 2 hits'
output=$(printf '2\n\n\n0\n' | ./os-sim)
expect 'Best fit'
if ./os-sim cpu </dev/null >/dev/null 2>&1; then
    echo 'Expected incomplete input to return an error.' >&2
    exit 1
fi
checks=$((checks + 1))
printf 'Passed %d checks.\n' "$checks"
