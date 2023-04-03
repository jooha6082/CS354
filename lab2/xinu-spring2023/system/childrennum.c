#include <xinu.h>

syscall childrennum(pid32 pid) {
    int num = 0;
    pid32 parent;
    for (parent = 0; parent < NPROC; parent++) {
        if (proctab[parent].prstate == PR_FREE) {
            continue;
        }
        if (proctab[parent].prparent == pid) {
            num++;
        }
    }
    return num;
}