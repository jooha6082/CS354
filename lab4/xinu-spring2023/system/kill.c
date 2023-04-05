/* kill.c - kill */

#include <xinu.h>

/*------------------------------------------------------------------------
 *  kill  -  Kill a process and remove it from the system
 *------------------------------------------------------------------------
 */
syscall	kill(
	  pid32		pid		/* ID of process to kill	*/
	)
{
    intmask mask;
    struct procent *prptr;
    struct procent *parentprptr;
    int32 i;

    mask = disable();
    if (isbadpid(pid) || (pid == NULLPROC)
        || ((prptr = &proctab[pid])->prstate) == PR_FREE) {
        restore(mask);
        return SYSERR;
    }

    if (--prcount <= 1) {
        xdone();
    }

    

    // Send the process termination message to the parent process
    send(prptr->prparent, pid);
    for (i = 0; i < 3; i++) {
        close(prptr->prdesc[i]);
    }
    freestk(prptr->prstkbase, prptr->prstklen);

    // Update parent process (prparent) status based on the child termination
    pid32 parentpid = prptr->prparent;



    if (parentpid != NULLPROC) {
        // kprintf("\nNOT IN NULLPROC\n");
        parentprptr = &proctab[parentpid];
        kprintf("\nparent pid : %d\n", parentpid);
        if (parentprptr->cbf != NULL) {
            cb_func = parentprptr->cbf; // Call the parent's callback function
            flag = 1;
        }
        for (i = 0; i < NPROC; i++) {
            if (parentprptr->prchildpid[i] == pid) {
                break;
            }
        }
        // If prchildstatus[pid] is 1, set it to 3 (child has terminated)
        if (parentprptr->prchildstatus[pid] == 1) {
            kprintf("\nITS IN ==1\nPID FOR THIS IS %d\n", pid);
            parentprptr->prchildstatus[pid] = 3;
            prptr->prstate = PR_FREE;
            prptr->prname[0] = NULLCH;
            prptr->prstkbase = NULL;
            prptr->prprio = 0;
            resched();
        } 
        // If prchildstatus[pid] is 2, set it to 4 (child has terminated and xchildwait unblocks parent)
        else if (parentprptr->prchildstatus[pid] == 2) {
            // kprintf("ITS IN ==2\nTHE PID IS: %d\n", pid);
            parentprptr->prchildstatus[pid] = 4;

            if (parentprptr->prstate == PR_CHLDWAIT) {
                parentprptr->prstate = PR_READY;
                insert(parentpid, readylist, parentprptr->prprio);

            }
        }

    }

    // Set the null process as the parent of the child processes being orphaned by the terminating process
    for (i = 0; i < NPROC; i++) {
        if (prptr->prchildpid[i] != NULLPROC) {
            proctab[prptr->prchildpid[i]].prparent = NULLPROC;
        }
    }

    // Handle the different states of the terminating process
    switch (prptr->prstate) {
    case PR_CURR:
        prptr->prstate = PR_FREE;	/* Suicide */
        resched();
        break;

    case PR_SLEEP:
    case PR_RECTIM:
        unsleep(pid);
        prptr->prstate = PR_FREE;
        break;

    case PR_WAIT:
        semtab[prptr->prsem].scount++;
        prptr->prstate = PR_FREE;
        break;

    case PR_SUSP:
        prptr->prstate = PR_FREE;
        break;

    case PR_CHLDWAIT: // New case for PR_CHLDWAIT state
        prptr->prstate = PR_FREE;
        break;

    default:
        prptr->prstate = PR_FREE;
        break;
    }
    restore(mask);
    return OK;
}