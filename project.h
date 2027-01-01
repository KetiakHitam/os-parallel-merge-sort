// Owner: Isac
// Functions our files share. Each owner writes their own.
// int functions return 0, or -1 if they fail, unless stated.

#ifndef PROJECT_H
#define PROJECT_H

#define MAX_NUMBERS 1000000
#define MAX_WORKERS 8

// workers.c, Isac
// Where a worker's chunk starts. The first worker is 0.
int chunk_start(int count, int workers, int worker);
int parallel_sort(int data[], int count, int workers);

// merge_sort.c, Bryan
// Returns how many numbers were read, or -1.
int load_dataset(const char *path, int data[], int max);
int merge_sort(int data[], int count);
// Chunk i starts at chunk_start(count, workers, i) and ends before chunk i + 1.
int merge_chunks(int data[], int count, int workers);
// Returns 1 if sorted, 0 if not.
int is_sorted(int data[], int count);

// threads.c, Yash
int sort_with_threads(int chunk[], int count, int worker);

// timer.c, Iqbal
double get_time_ms(void);

// scheduler.c, Iqbal
void run_scheduling(void);

#endif
