#include <xinu.h>

syscall childrennum(pid32 pid) {

    if(proctab[pid].prstate == PR_FREE) {
        return SYSERR;
    }

    return proctab[pid].pr_children;
}