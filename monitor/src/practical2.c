/*
 * practical2.c - a fake job that uses 4 CPU cores at 100% and ~1 GiB of RAM
 *
 * Compile:  gcc practical2.c -o practical2
 * Run:      ./practical2          (exits by itself after 5 minutes)
 *
 * While it runs, open htop in another terminal, filter to your user (u),
 * and press F5 (tree view). You should see one "practical2" parent with
 * 4 children:
 *   - 4 processes at %CPU around 100% (4 cores in total)
 *   - MRES around 1024 MB
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define RUN_SECONDS 300
#define NB_WORKERS  4
#define MEM_BYTES   (1ull * 1024 * 1024 * 1024)   /* 1 GiB */
#define PAGE        4096

static volatile sig_atomic_t stop = 0;

static void on_signal(int sig)
{
    (void)sig;
    stop = 1;   /* lets the parent clean up the children on Ctrl-C */
}

int main(void)
{
    time_t deadline = time(NULL) + RUN_SECONDS;
    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);

    pid_t children[NB_WORKERS] = {0};

    /* Fork 4 children that each spin on one core. They are forked BEFORE
     * the memory allocation, so only the parent shows the 1 GiB in htop
     * (children would otherwise share it and also appear as 1 GiB each). */
    for (int i = 0; i < NB_WORKERS; i++) {
        children[i] = fork();
        if (children[i] < 0) {
            perror("fork");
            stop = 1;
            break;
        }
        if (children[i] == 0) {           /* child: burn one core */
            volatile long counter = 0;
            while (!stop && time(NULL) < deadline)
                counter++;
            _exit(0);
        }
    }

    /* Parent: take the memory and touch one byte per page, so the system
     * really counts it as used (untouched pages would not show up in htop). */
    volatile char *mem = malloc(MEM_BYTES);
    if (mem == NULL) {
        fprintf(stderr, "Could not allocate 1 GiB of memory\n");
        stop = 1;
    } else {
        for (size_t i = 0; i < MEM_BYTES; i += PAGE)
            mem[i] = 1;
    }

    printf("%s: running %d seconds (PID %d).\n", __FILE__, RUN_SECONDS, getpid());
    printf("Open htop in another terminal, filter to your user, press F5.\n");
    fflush(stdout);

    /* Parent: wait (using no CPU) until the deadline or Ctrl-C. */
    while (!stop && time(NULL) < deadline)
        sleep(1);

    for (int i = 0; i < NB_WORKERS; i++)
        if (children[i] > 0)
            kill(children[i], SIGTERM);
    for (int i = 0; i < NB_WORKERS; i++)
        if (children[i] > 0)
            waitpid(children[i], NULL, 0);

    free((void *)mem);
    return 0;
}
