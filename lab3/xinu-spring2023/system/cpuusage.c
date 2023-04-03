#include <xinu.h>

syscall cpuusage(pid32 pid) {
    if (isbadpid(pid)) {
        return SYSERR;
    }
    struct procent *prptr = &proctab[pid];
    if (prptr->prstate == PR_CURR) { 
        return prptr->prcpu + currcpu; 
    } else if (prptr->prstate != PR_FREE) {
        return prptr->prcpu;
    } else { 
        return SYSERR;
    }
}