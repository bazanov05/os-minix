#include <lib.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define COMPUTE_ITERS 50000000UL
#define INTER_ITERS    5000000UL
#define INTER_STEPS    6
#define IO_STEPS       5

int main(int argc, char *argv[]) {
    message m;
    pid_t pid;
    int target_class;
    int workload_type;
    volatile unsigned long i;
    int step;
    time_t start_t, end_t;

    /* validate the number of args */
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <class: 0|1|2> <type: 0|1|2>\n", argv[0]);
        return 1;
    }

    pid = getpid();
    target_class = atoi(argv[1]);
    workload_type = atoi(argv[2]);

    /* prepare message for syscall */
    m.m1_i1 = pid;
    m.m1_i2 = target_class;

    /* set own scheduling class */
    if (_syscall(MM, SET_PRIORITY, &m) < 0) {
        perror("Error setting class");
        return 1;
    }

    start_t = time(NULL);
    printf("[START] PID: %d | class: %d | type: %d | t=%ld\n",
           pid, target_class, workload_type, (long)start_t);
    fflush(stdout);

    if (workload_type == 0) {
        /* CPU-bound workload: pure computation without blocking */
        for (i = 0; i < COMPUTE_ITERS; i++) {
            /* burn CPU */
        }
    } else if (workload_type == 1) {
        /* interactive workload: periodic short bursts of CPU and output */
        for (step = 1; step <= INTER_STEPS; step++) {
            for (i = 0; i < INTER_ITERS; i++) {
                /* simulate short work burst */
            }
            printf("  PID %d (cls %d): interactive step %d/%d\n",
                   pid, target_class, step, INTER_STEPS);
            fflush(stdout);
        }
    } else if (workload_type == 2) {
        /* I/O-bound workload: frequent blocking with minimal CPU usage */
        for (step = 1; step <= IO_STEPS; step++) {
            sleep(1);
            printf("  PID %d (cls %d): I/O tick %d/%d\n",
                   pid, target_class, step, IO_STEPS);
            fflush(stdout);
        }
    } else {
        fprintf(stderr, "Invalid workload type. Use 0, 1, or 2.\n");
        return 1;
    }

    end_t = time(NULL);
    printf("[END] PID: %d | cls: %d | type: %d | start=%ld | end=%ld | elapsed=%lds\n",
           pid, target_class, workload_type,
           (long)start_t, (long)end_t, (long)(end_t - start_t));
    fflush(stdout);

    return 0;
}