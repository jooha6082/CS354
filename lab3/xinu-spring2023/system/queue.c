/* queue.c - enqueue, dequeue */

#include <xinu.h>

extern int msclkcounter2;
struct qentry	queuetab[NQENT];	/* Table of process queues	*/

/*------------------------------------------------------------------------
 *  enqueue  -  Insert a process at the tail of a queue
 *------------------------------------------------------------------------
 */
pid32	enqueue(
	  pid32		pid,		/* ID of process to insert	*/
	  qid16		q		/* ID of queue to use		*/
	)
{
	qid16	tail, prev;		/* Tail & previous node indexes	*/

	if (isbadqid(q) || isbadpid(pid)) {
		return SYSERR;
	}

	tail = queuetail(q);
	prev = queuetab[tail].qprev;

	queuetab[pid].qnext  = tail;	/* Insert just before tail node	*/
	queuetab[pid].qprev  = prev;
	queuetab[prev].qnext = pid;
	queuetab[tail].qprev = pid;

	proctab[pid].prbeginready = msclkcounter2;

	return pid;
}

/*------------------------------------------------------------------------
 *  dequeue  -  Remove and return the first process on a list
 *------------------------------------------------------------------------
 */
pid32	dequeue(
	  qid16		q		/* ID queue to use		*/
	)
{
	pid32	pid;			/* ID of process removed	*/

	if (isbadqid(q)) {
		return SYSERR;
	} else if (isempty(q)) {
		return EMPTY;
	}

	pid = getfirst(q);

	/* Update prresptime and prctxswcount for the process */
	if (proctab[pid].prctxswcount == 0) {
		proctab[pid].prresptime = msclkcounter2 - proctab[pid].prbeginready;
	} else {
		uint32 time_in_ready = msclkcounter2 - proctab[pid].prbeginready;
		if (time_in_ready == 0) {
			time_in_ready = 1;
		}
		proctab[pid].prresptime += time_in_ready;
	}
	proctab[pid].prctxswcount++;

	queuetab[pid].qprev = EMPTY;
	queuetab[pid].qnext = EMPTY;
	return pid;
}
