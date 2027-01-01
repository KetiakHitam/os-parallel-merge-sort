// Owner: Isac
// To run: ./main <dataset file> <number of workers>

#include <stdio.h>
#include <stdlib.h>
#include "project.h"

int sequential[MAX_NUMBERS];
int parallel[MAX_NUMBERS];

int main(int argc, char *argv[])
{
    if (argc != 3) {
        printf("Usage: %s <dataset file> <number of workers>\n", argv[0]);
        return 1;
    }

    int workers = atoi(argv[2]);
    if (workers < 1 || workers > MAX_WORKERS) {
        printf("Workers must be from 1 to %d\n", MAX_WORKERS);
        return 1;
    }

    int count = load_dataset(argv[1], sequential, MAX_NUMBERS);
    if (count < 1) {
        printf("Could not load any numbers from %s\n", argv[1]);
        return 1;
    }
    printf("Loaded %d numbers\n", count);

    for (int i = 0; i < count; i++)
        parallel[i] = sequential[i];

    double start = get_time_ms();
    if (merge_sort(sequential, count) != 0) {
        printf("Sequential sort failed\n");
        return 1;
    }
    double sequential_ms = get_time_ms() - start;

    start = get_time_ms();
    if (parallel_sort(parallel, count, workers) != 0) {
        printf("Parallel sort failed\n");
        return 1;
    }
    double parallel_ms = get_time_ms() - start;

    if (!is_sorted(sequential, count) || !is_sorted(parallel, count)) {
        printf("FAIL: the output is not sorted\n");
        return 1;
    }
    for (int i = 0; i < count; i++) {
        if (sequential[i] != parallel[i]) {
            printf("FAIL: the results differ at position %d\n", i);
            return 1;
        }
    }
    printf("\nPASS: both results are sorted and the same\n");
    printf("Sequential: %.2f ms\n", sequential_ms);
    printf("Parallel:   %.2f ms with %d worker(s)\n", parallel_ms, workers);

    run_scheduling();
    return 0;
}
