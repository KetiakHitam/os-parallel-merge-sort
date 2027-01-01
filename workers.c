// Owner: Isac
// Sorts the numbers using worker processes and shared memory.

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <semaphore.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include "project.h"

typedef struct {
    int start;
    int count;
    int pid;
    int finish_order;
} Task;

typedef struct {
    sem_t ready;    // makes workers wait for their tasks
    sem_t lock;     // protects finished
    int finished;
    Task tasks[MAX_WORKERS];
    int data[MAX_NUMBERS];
} SharedMemory;

int chunk_start(int count, int workers, int worker)
{
    // The last worker also takes the leftover numbers.
    if (worker == workers)
        return count;
    return worker * (count / workers);
}

static SharedMemory *create_shared_memory(void)
{
    char name[50];
    SharedMemory *shared;

    // The PID keeps two running copies apart.
    sprintf(name, "/os_merge_sort_%d", (int)getpid());

    int fd = shm_open(name, O_CREAT | O_RDWR, 0600);
    if (fd < 0) {
        perror("shm_open failed");
        return NULL;
    }

    if (ftruncate(fd, sizeof(SharedMemory)) < 0) {
        perror("ftruncate failed");
        close(fd);
        shm_unlink(name);
        return NULL;
    }

    shared = mmap(0, sizeof(SharedMemory), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    // Removes only the name. The memory is freed when all processes end.
    close(fd);
    shm_unlink(name);

    if (shared == MAP_FAILED) {
        perror("mmap failed");
        return NULL;
    }

    // 1 = shared between processes, not threads.
    if (sem_init(&shared->ready, 1, 0) < 0 || sem_init(&shared->lock, 1, 1) < 0) {
        perror("sem_init failed");
        munmap(shared, sizeof(SharedMemory));
        return NULL;
    }

    shared->finished = 0;
    return shared;
}

static void remove_shared_memory(SharedMemory *shared)
{
    sem_destroy(&shared->ready);
    sem_destroy(&shared->lock);
    munmap(shared, sizeof(SharedMemory));
}

static void run_worker(SharedMemory *shared, int worker)
{
    Task *task = &shared->tasks[worker];

    if (sem_wait(&shared->ready) < 0) {
        perror("sem_wait failed");
        exit(1);
    }

    task->pid = getpid();
    printf("Worker %d started: PID %d, parent PID %d, %d numbers from position %d\n",
           worker + 1, task->pid, (int)getppid(), task->count, task->start);

    if (sort_with_threads(&shared->data[task->start], task->count, worker) != 0) {
        fprintf(stderr, "Worker %d could not sort its chunk\n", worker + 1);
        exit(1);
    }

    // Critical section
    if (sem_wait(&shared->lock) < 0) {
        perror("sem_wait failed");
        exit(1);
    }
    shared->finished++;
    task->finish_order = shared->finished;
    sem_post(&shared->lock);

    exit(0);
}

// Returns how many workers failed.
static int wait_for_workers(pid_t pids[], int workers)
{
    int failed = 0;

    for (int i = 0; i < workers; i++) {
        int status;
        if (waitpid(pids[i], &status, 0) < 0) {
            perror("waitpid failed");
            failed++;
        } else if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            fprintf(stderr, "Worker %d (PID %d) failed\n", i + 1, (int)pids[i]);
            failed++;
        }
    }
    return failed;
}

static void print_tasks(SharedMemory *shared, int workers)
{
    printf("\nWorker      PID    Start    Count  Finished\n");
    for (int i = 0; i < workers; i++) {
        Task *task = &shared->tasks[i];
        printf("%6d %8d %8d %8d %9d\n", i + 1, task->pid, task->start,
               task->count, task->finish_order);
    }
    printf("Workers finished: %d of %d\n", shared->finished, workers);
}

int parallel_sort(int data[], int count, int workers)
{
    pid_t pids[MAX_WORKERS];
    int result = -1;

    if (workers < 1 || workers > MAX_WORKERS) {
        fprintf(stderr, "Workers must be from 1 to %d\n", MAX_WORKERS);
        return -1;
    }
    if (count < 0 || count > MAX_NUMBERS) {
        fprintf(stderr, "Count must be from 0 to %d\n", MAX_NUMBERS);
        return -1;
    }

    SharedMemory *shared = create_shared_memory();
    if (shared == NULL)
        return -1;

    // Without this, each child prints old text again.
    fflush(stdout);

    for (int i = 0; i < workers; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("fork failed");
            for (int j = 0; j < i; j++)
                kill(pids[j], SIGTERM);
            wait_for_workers(pids, i);
            remove_shared_memory(shared);
            return -1;
        }
        if (pids[i] == 0)
            run_worker(shared, i);
    }

    for (int i = 0; i < count; i++)
        shared->data[i] = data[i];

    for (int i = 0; i < workers; i++) {
        shared->tasks[i].start = chunk_start(count, workers, i);
        shared->tasks[i].count = chunk_start(count, workers, i + 1) - shared->tasks[i].start;
    }

    // Tasks are written, so let the workers start.
    for (int i = 0; i < workers; i++)
        sem_post(&shared->ready);

    if (wait_for_workers(pids, workers) == 0) {
        print_tasks(shared, workers);

        if (merge_chunks(shared->data, count, workers) == 0) {
            for (int i = 0; i < count; i++)
                data[i] = shared->data[i];
            result = 0;
        }
    }

    remove_shared_memory(shared);
    return result;
}
