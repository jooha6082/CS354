/* clkdisp.s - clkdisp (x86) */

/*------------------------------------------------------------------------
 * clkdisp  -  Interrupt dispatcher for clock interrupts (x86 version)
 *------------------------------------------------------------------------
 */
#include <icu.s>
		.text
		.globl	clkdisp		# Clock interrupt dispatcher
		//.global msclkcounter1

clkdisp:
		pushal			# Save registers
		cli			# Disable further interrupts
		movb	$EOI,%al	# Reset interrupt
		outb	%al,$OCW1_2

		movl msclkcounter1, %eax
		addl $1, %eax
		movl %eax, msclkcounter1

		call	clkhandler	# Call high level handler


		sti			# Restore interrupt status
		popal			# Restore registers
		iret			# Return from interrupt
