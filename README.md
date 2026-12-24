# Parallel Merge Sort and CPU Scheduling

CSN6214 Operating Systems, Trimester 2630, group assignment.

A C program for Ubuntu that sorts 1,000,000 integers with merge sort, first the normal way and then split across several processes and threads. It checks that both give the same result and compares how long they take. It also simulates two CPU scheduling algorithms.

Status: not started. The code is still to be added.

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

## Who does what

| Part | Owner | Status |
|---|---|---|
| Worker processes, splitting data, shared memory, semaphores, Makefile | Isac | To do |
| Loading data, normal merge sort, merging chunks, checking output | Bryan | To do |
| Threads inside each process, process and thread info | Yash | To do |
| FCFS and SJF, timing, worker tests, graphs | Iqbal | To do |

## How to run

Needs Ubuntu with `gcc` and `make`:

```
sudo apt install build-essential
```

Build and run steps will be added with the Makefile.
