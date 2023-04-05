#include <xinu.h>

void (*cb_func)(void) = NULL;
int flag = 0;

syscall cbchildregister(void (*cbf)(void)) {
    struct procent *prptr = &proctab[currpid];
    if (prptr->cbf != NULL) {
        kprintf("\nits in notntontontotn\n");
        return SYSERR;
    }
    prptr->cbf = cbf;
    cb_func = cbf;
    kprintf("\nflag:%d\n", flag);
    kprintf("currpid: %d\n", currpid);
    return OK;
}