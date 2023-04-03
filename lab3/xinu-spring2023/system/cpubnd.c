#include <xinu.h>

extern int msclkcounter2;

void cpubnd(void) {
    uint32 cpustart = proctab[currpid].prcpu;
    uint32 stop_time = msclkcounter2 + STOPPINGTIME;
    while (msclkcounter2 < stop_time) {
        
    }
    kprintf("PID %d (CPU-bound): msclkcounter2=%u, CPU usage=%u%%, response time=%u ms\n",
            currpid, msclkcounter2, (((proctab[currpid].prcpu - cpustart) * 100) / (msclkcounter2 - cpustart)),
            proctab[currpid].prresptime);
    return;
}