#include <xinu.h>

extern int msclkcounter2;

syscall responsetime(pid32 pid)
{
    if (isbadpid(pid)) {
        return SYSERR;
    }

    struct procent *prptr = &proctab[pid];

    if (prptr->prstate == PR_FREE) {
        return SYSERR;
    }

    uint32 prctxswcount = prptr->prctxswcount;
    uint32 prbeginready = prptr->prbeginready;
    uint32 prresptime = prptr->prresptime;
    uint32 elapsed = 0;

    if (prptr->prstate == PR_READY) {
        elapsed = msclkcounter2 - prbeginready;
    } else if (prptr->prstate == PR_CURR) {
        elapsed = prresptime + (msclkcounter2 - prbeginready);
    } else {
        elapsed = prresptime;
    }

    return elapsed / (prctxswcount + 1);
}