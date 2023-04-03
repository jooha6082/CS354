#include <xinu.h>

#define STOPPINGTIME 8000 

extern int msclkcounter2;

void iobnd(void)
{
    uint32 i, j;
    uint32 start_time = msclkcounter2;
    uint32 cpustart = proctab[currpid].prcpu;
    while ((msclkcounter2 - start_time) < STOPPINGTIME)
    {
        for (i = 0; i < 1000; i++)
        {
            for (j = 0; j < 1000; j++)
            {

            }
        }
        sleepms(80); 
    }
    kprintf("PID: %d (I/O-bound), msclkcounter2=%d, CPU usage=%d%%, response time=%d ms\n", getpid(), msclkcounter2, (((proctab[currpid].prcpu - cpustart) * 100) / (msclkcounter2 - cpustart)), (msclkcounter2 - start_time));
}