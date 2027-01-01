# Parallel Merge Sort and CPU Scheduling

CSN6214 Operating Systems, Trimester 2630, group assignment.

A C program for Ubuntu that sorts 1,000,000 integers with merge sort, first the normal way and then split across several processes and threads. It checks that both give the same result and compares how long they take. It also simulates two CPU scheduling algorithms.

Status: `make` does not work until every file below is finished. `make check` and `make demo` work now.

## How it works

1. Load the dataset.
2. Sort it with normal merge sort and time it.
3. Split the data into chunks, one per worker process.
4. Each worker sorts its chunk using threads.
5. Workers pass their sorted chunks back through shared memory. Semaphores control the access.
6. The parent process waits for the workers and merges the chunks.
7. Check that both sorted results are the same and compare the times.

The parallel sort is tested with 1, 2 and 4 workers.

The scheduling simulation runs First Come First Served (FCFS) and Shortest Job First (SJF). It shows a Gantt chart with waiting, turnaround and response times.

## Files

| File | What it does | Owner | Status |
|---|---|---|---|
| `main.c` | Runs both sorts, compares them, runs the scheduling | Isac | Done |
| `project.h` | Lists the functions our files share | Isac | Done |
| `workers.c` | Worker processes, splitting data, shared memory, semaphores | Isac | Done |
| `check_workers.c` | Checks `workers.c` on its own | Isac | Done |
| `lock_demo.c` | Shows a shared counter with and without a semaphore | Isac | Done |
| `Makefile` | Builds everything | Isac | Done |
| `merge_sort.c` | Loads the data, normal merge sort, merges chunks, checks the order | Bryan | To do |
| `threads.c` | Sorts one chunk using threads, prints thread info | Yash | To do |
| `scheduler.c` | FCFS and SJF with Gantt chart | Iqbal | To do |
| `timer.c` | Measures time | Iqbal | To do |

Each "To do" file needs the functions listed under its name in `project.h`. Add `#include "project.h"` at the top.

## How to run

Needs Ubuntu with `gcc` and `make`:

```
sudo apt install build-essential
```

Check the worker code, and see why the semaphore is needed:

```
make check
make demo
```

Full program, once every file is in. Put the dataset in this folder as `dataset.txt`:

```
make
./main dataset.txt 4
```

The last number is how many workers to use, from 1 to 8.
