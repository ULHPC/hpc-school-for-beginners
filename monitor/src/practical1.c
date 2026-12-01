/*
 * practical1.c - a fake job that uses 1 CPU core at 100% and ~5 GiB of RAM
 *
 * Compile:  gcc practical1.c -o practical1
 * Run:      ./practical1          (exits by itself after 5 minutes)
 *
 * While it runs, open htop in another terminal and filter to your user (u).
 * You should see one "practical1" process:
 *   - %CPU around 100%  (= exactly one core)
 *   - MRES around 5120 MB
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RUN_SECONDS 300
#define MEM_BYTES   (5ull * 1024 * 1024 * 1024)   /* 5 GiB */
#define PAGE        4096

int main(void)
{
    time_t deadline = time(NULL) + RUN_SECONDS;

    /* Take the memory and touch one byte per page, so the system really
     * counts it as used (untouched pages would not show up in htop). */
    volatile char *mem = malloc(MEM_BYTES);
    if (mem == NULL) {
        fprintf(stderr, "Could not allocate 5 GiB of memory\n");
        return 1;
    }
    for (size_t i = 0; i < MEM_BYTES; i += PAGE)
        mem[i] = 1;

    printf("%s: running %d seconds (PID %d).\n", __FILE__, RUN_SECONDS, getpid());
    printf("Open htop in another terminal and look for this process.\n");
    fflush(stdout);

    /* Spin on one core until the deadline. */
    volatile long counter = 0;
    while (time(NULL) < deadline)
        counter++;

    free((void *)mem);
    return 0;
}
