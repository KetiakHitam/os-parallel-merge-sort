# Owner: Isac
# make         builds the full program, needs every file
# make check   checks the worker code
# make demo    shows the counter with and without a semaphore
# make clean   removes the built programs

CC = gcc
CFLAGS = -Wall -Wextra -pthread
FILES = main.c workers.c merge_sort.c threads.c scheduler.c timer.c

main: $(FILES) project.h
	$(CC) $(CFLAGS) -o main $(FILES) -lrt

check: check_workers
	./check_workers

check_workers: check_workers.c workers.c project.h
	$(CC) $(CFLAGS) -o check_workers check_workers.c workers.c -lrt

demo: lock_demo
	./lock_demo

lock_demo: lock_demo.c
	$(CC) $(CFLAGS) -o lock_demo lock_demo.c -lrt

clean:
	rm -f main check_workers lock_demo

.PHONY: check demo clean
