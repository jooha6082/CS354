#include <xinu.h>

void chameleon(void)
{
    int i, cpuprio, ioprio;

    for (i = 0; i < 2; i++) {
        cpuprio = getprio(currpid);
        resume(create(cpubnd, 1024, cpuprio + 1, "CPU Process", 0));
        sleepms(50);
    }

    for (i = 0; i < 2; i++) {
        ioprio = getprio(currpid);
        resume(create(iobnd, 1024, ioprio - 1, "I/O Process", 0));
        sleepms(50);
    }

    for (i = 0; i < 4; i++) {
        receive();
    }
}