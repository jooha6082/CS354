/* ctxsw.S - ctxsw (for x86) */

		.text
		.globl	ctxsw

/*------------------------------------------------------------------------
 * ctxsw -  X86 context switch; the call is ctxsw(&old_sp, &new_sp)
 *------------------------------------------------------------------------
 */
ctxsw:
		pushl	%ebp		/* Push ebp onto stack		*/
		movl	%esp,%ebp	/* Record current SP in ebp	*/
		pushfl			/* Push flags onto the stack	*/
		pushal			/* Push general regs. on stack	*/

		/* Save old segment registers here, if multiple allowed */

		movl	8(%ebp),%eax	/* Get mem location in which to	*/
					/*   save the old process's SP	*/
		movl	%esp,(%eax)	/* Save old process's SP	*/
		movl	12(%ebp),%eax	/* Get location from which to	*/
					/*   restore new process's SP	*/

		/* The next instruction switches from the old process's	*/
		/*   stack to the new process's stack.			*/

		movl	(%eax),%esp	/* Pop up new process's SP	*/

		/* Restore new seg. registers here, if multiple allowed */

		movl	20(%ebp), %eax     /* Get the old process's pointer */
		addl	$16, %eax          /* Add an offset of 16 to get the prcpu field */
		movl	currcpu, %edx      /* Get the current value of currcpu */
		addl	(%eax), %edx       /* Add the current value of prcpu to currcpu */
		movl	%edx, (%eax)       /* Store the updated value in prcpu */
		movl	$0, currcpu        /* Reset currcpu to 0 */

		/* Update prbeginready and prresptime for the new process */
		movl    24(%ebp), %eax /* Get the new process's pointer */
		movl    msclkcounter2, %ecx /* Get current system time */
		subl    (%eax), %ecx   /* Subtract prbeginready from system time */
		cmpl    $0, %ecx       /* Check if difference is zero */
		je      overestimate 
		addl    %ecx, 28(%eax) /* Add difference to prresptime */
		incl    16(%eax)      /* Increment prctxswcount */
		jmp     ctxsw_exit     /* Jump to ctxsw_exit */
	overestimate:
		incl    16(%eax)      /* Increment prctxswcount */
		incl    28(%eax)      /* Increment prresptime by 1 msec */
	ctxsw_exit:
		popal           /* Restore general registers      */
		movl    4(%esp),%ebp   /* Pick up ebp before restoring interrupts */
		popfl           /* Restore interrupt mask     */
		add 	$4,%esp     /* Skip saved value of ebp     */
		ret         /* Return to new process        */
