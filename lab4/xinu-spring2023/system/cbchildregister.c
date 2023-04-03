#include <xinu.h>

void (*cb_func)(void) = NULL;
pid32 cb_func_process = -1;

syscall cbchildregister(void (*cbf)(void)) {
    if (cb_func != NULL) {
        return SYSERR;
    }
    cb_func = cbf;
    cb_func_process = currpid;
    return OK;
}