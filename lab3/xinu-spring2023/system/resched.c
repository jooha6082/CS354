/* resched.c - resched, resched_cntl */

#include <xinu.h>
#include <xsched.h>

extern int msclkcounter2;
struct defer Defer;

struct xsched_tab xdynprio[6]; // Declare global XINU scheduling table indexed by priority

/*------------------------------------------------------------------------
 *  resched  -  Reschedule processor to highest priority eligible process
 *------------------------------------------------------------------------
 */
void resched(void) /* Assumes interrupts are disabled */
{
    struct procent *ptold; /* Ptr to table entry for old process */
    struct procent *ptnew; /* Ptr to table entry for new process */
    uint32 currtime;
    int32 remainingquantum = 0;

    /* If rescheduling is deferred, record attempt and return */
    if (Defer.ndefers > 0)
    {
        Defer.attempt = TRUE;
        return;
    }

    /* Point to process table entry for the current (old) process */
    ptold = &proctab[currpid];

    /* Update prcpu for the old process */
    ptold->prcpu += currcpu;

    if (ptold->prstate == PR_CURR)
    { /* Process remains eligible */
        if (ptold->prprio > firstkey(readylist))
        {
            return;
        }

        /* Update prresptime and prctxswcount for the old process */
        currtime = msclkcounter2;
        uint32 resptime = currtime - ptold->prbeginready;
        if (resptime == 0)
        {
            resptime = 1; // set the value to 1 msec if the difference is 0
        }
        ptold->prresptime += resptime;
        ptold->prctxswcount++;

        /* Old process will no longer remain current */
        ptold->prstate = PR_READY;
        insert(currpid, readylist, ptold->prprio);
    }

    /* Force context switch to highest priority ready process */
    currpid = dequeue(readylist);
    ptnew = &proctab[currpid];
    ptnew->prstate = PR_CURR;

    currcpu = 0;

    if (ptnew->prprio == 0) {
        preempt = QUANTUM;
    } else {
        preempt = xdynprio[ptnew->prprio].xquantum;
    }

    /* Save the remaining quantum for the current process */
    ptold->prquantum = remainingquantum;

    ctxsw(&ptold->prstkptr, &ptnew->prstkptr);

    /* Old process returns here when resumed */
    return;
}

/*------------------------------------------------------------------------
 *  resched_cntl  -  Control whether rescheduling is deferred or allowed
 *------------------------------------------------------------------------
 */
status	resched_cntl(		/* Assumes interrupts are disabled	*/
	  int32	defer		/* Either DEFER_START or DEFER_STOP	*/
	)
{
	switch (defer) {

	    case DEFER_START:	/* Handle a deferral request */

		if (Defer.ndefers++ == 0) {
			Defer.attempt = FALSE;
		}
		return OK;

	    case DEFER_STOP:	/* Handle end of deferral */
		if (Defer.ndefers <= 0) {
			return SYSERR;
		}
		if ( (--Defer.ndefers == 0) && Defer.attempt ) {
			resched();
		}
		return OK;

	    default:
		return SYSERR;
	}
}
