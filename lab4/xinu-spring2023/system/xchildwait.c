#include <xinu.h>

syscall xchildwait(uint16 mode, pid32 childpid) {
    struct procent *prptr;
    struct procent *parent_prptr;
    int32 is_child = 0;
    uint32 i;


    // Check if the mode is valid (0 or 1) and if the child PID is not bad


    parent_prptr = &proctab[currpid];

    // Check if the specified child PID belongs to the current process
    for (i = 0; i < NPROC; i++) {
                    //kprintf("\nNOT EVEN IN IFK\n");

        if (parent_prptr->prchildpid[i] == childpid) {
            is_child = 1;
            kprintf("\nBAD IS_CHILD\n");

            break;
        }
    }

    // If the specified child PID is not a child of the current process, return an error
    if (!is_child) {
                    kprintf("\nchild? %d\n", parent_prptr->prchildpid[i]);
                    kprintf("currpid: %d\n", getpid());
                    kprintf("childpid: %d\n", childpid);
                    kprintf("\nWWQ IN IS-CHILD\n");

        return SYSERR;
    }

    prptr = &proctab[childpid];
    kprintf("\nOUTSIDE OF CONDITIONS\n");

    // Mode 0: Block the parent process until the child process terminates
    if (mode == 0) {

        if (mode > 1 || isbadpid(childpid)) {
        
            kprintf("\nBAD PID CHECK\nMODE IS %d\nCHILDPID IS %d\n", mode, childpid);

        return SYSERR;
        }
        kprintf("\nINSIDE OF BLOCKING\n");
        // If the child has already terminated, update the child status and return the child PID
        if (parent_prptr->prchildstatus[childpid] == 3) {
            parent_prptr->prchildstatus[childpid] = 4;
            return childpid;
        }

        // Set the parent's state to PR_CHLDWAIT, update the child status, and reschedule
        parent_prptr->prstate = PR_CHLDWAIT;
        parent_prptr->prchildstatus[childpid] = 2;
        resched();
        return childpid;
    } 
    // Mode 1: Non-blocking mode, return the child PID if the child process has terminated
    else {
        kprintf("\nITS IN NON-BLOCKING\n");
        if (parent_prptr->prchildstatus[childpid] == 3) {
            parent_prptr->prchildstatus[childpid] = 4;
            kprintf("\nITS CHANGING 3 TO 4\n");
            return childpid;
        } 

        else {
            kprintf("\nITS NOT CHANGING \n");

            return SYSERR;
        }
    }

    return SYSERR;
}
