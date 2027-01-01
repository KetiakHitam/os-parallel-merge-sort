// Owner: Isac
// Counts with and without a semaphore. To run: make demo

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#define PROCESSES 4
#define TIMES 1000000

typedef struct {
    sem_t lock;
    int without_lock;
    int with_lock;
} Counters;

int main()
{
    const char *name = "/os_lock_demo";
    int failed = 0;

    int fd = shm_open(name, O_CREAT | O_RDWR, 0600);
    if (fd < 0 || ftruncate(fd, sizeof(Counters)) < 0) {
        perror("Shared memory failed");
        return 1;
    }

    Counters *shared = mmap(0, sizeof(Counters), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    shm_unlink(name);
    if (shared == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    shared->without_lock = 0;
    shared->with_lock = 0;
    if (sem_init(&shared->lock, 1, 1) < 0) {
        perror("sem_init failed");
        return 1;
    }

    for (int i = 0; i < PROCESSES; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            failed = 1;
            break;
        }
        if (pid == 0) {
            for (int j = 0; j < TIMES; j++)
                shared->without_lock++;

            for (int j = 0; j < TIMES; j++) {
                sem_wait(&shared->lock);
                shared->with_lock++;
                sem_post(&shared->lock);
            }
            exit(0);
        }
    }

    while (wait(NULL) > 0)
        ;

    printf("Expected:          %d\n", PROCESSES * TIMES);
    printf("Without semaphore: %d\n", shared->without_lock);
    printf("With semaphore:    %d\n", shared->with_lock);

    sem_destroy(&shared->lock);
    munmap(shared, sizeof(Counters));
    return failed;
}
