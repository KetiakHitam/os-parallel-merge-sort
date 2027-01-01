// Owner: Isac
// Checks workers.c with a simple sort and merge. To run: make check

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "project.h"

#define NORMAL 0
#define RETURN_ERROR 1
#define CRASH 2

int behaviour = NORMAL;
int workers_used = 0;
int merged = 0;
int wrong = 0;

static void bubble_sort(int data[], int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (data[j] > data[j + 1]) {
                int temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

int sort_with_threads(int chunk[], int count, int worker)
{
    if (worker == workers_used - 1 && behaviour == RETURN_ERROR)
        return -1;
    if (worker == workers_used - 1 && behaviour == CRASH)
        kill(getpid(), SIGKILL);
    bubble_sort(chunk, count);
    return 0;
}

int merge_chunks(int data[], int count, int workers)
{
    merged = 1;

    // Fail if a worker did not sort its chunk.
    for (int w = 0; w < workers; w++) {
        for (int i = chunk_start(count, workers, w) + 1; i < chunk_start(count, workers, w + 1); i++) {
            if (data[i - 1] > data[i])
                return -1;
        }
    }
    bubble_sort(data, count);
    return 0;
}

static void report(const char *name, int ok)
{
    printf("%s: %s\n\n", ok ? "PASS" : "FAIL", name);
    if (!ok)
        wrong++;
}

static int sorts_correctly(int count, int workers, int limit)
{
    int data[2000], answer[2000];

    for (int i = 0; i < count; i++) {
        data[i] = rand() % limit - limit / 2;
        answer[i] = data[i];
    }
    bubble_sort(answer, count);

    workers_used = workers;
    if (parallel_sort(data, count, workers) != 0)
        return 0;
    for (int i = 0; i < count; i++) {
        if (data[i] != answer[i])
            return 0;
    }
    return 1;
}

// A failed worker must stop the merge and leave the numbers alone.
static int failure_is_reported(int type)
{
    int data[4] = {4, 3, 2, 1};

    behaviour = type;
    workers_used = 2;
    merged = 0;
    int result = parallel_sort(data, 4, 2);
    behaviour = NORMAL;

    return result == -1 && merged == 0 && data[0] == 4 && data[1] == 3 && data[2] == 2 && data[3] == 1;
}

int main()
{
    int data[4] = {4, 3, 2, 1};

    report("10 numbers, 4 workers: chunks start at 0, 2, 4, 6 and end at 10",
           chunk_start(10, 4, 0) == 0 && chunk_start(10, 4, 1) == 2 &&
           chunk_start(10, 4, 2) == 4 && chunk_start(10, 4, 3) == 6 &&
           chunk_start(10, 4, 4) == 10);

    report("2000 numbers, 1 worker", sorts_correctly(2000, 1, 100000));
    report("2000 numbers, 2 workers", sorts_correctly(2000, 2, 100000));
    report("2000 numbers, 4 workers", sorts_correctly(2000, 4, 100000));
    report("1999 numbers, 4 workers, does not divide evenly", sorts_correctly(1999, 4, 100000));
    report("2000 numbers, 4 workers, many repeats", sorts_correctly(2000, 4, 5));
    report("3 numbers, 8 workers, some have nothing to do", sorts_correctly(3, 8, 100));
    report("0 numbers, 2 workers", sorts_correctly(0, 2, 100));

    report("0 workers is refused", parallel_sort(data, 4, 0) == -1);
    report("9 workers is refused", parallel_sort(data, 4, MAX_WORKERS + 1) == -1);
    report("Too many numbers is refused", parallel_sort(data, MAX_NUMBERS + 1, 2) == -1);

    report("Worker returns an error", failure_is_reported(RETURN_ERROR));
    report("Worker crashes", failure_is_reported(CRASH));

    if (wrong == 0)
        printf("ALL CHECKS PASSED\n");
    else
        printf("%d CHECKS FAILED\n", wrong);
    return wrong != 0;
}
