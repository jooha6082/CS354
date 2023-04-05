/* clkdisp.s - clkdisp (x86) */

/*------------------------------------------------------------------------
 * clkdisp  -  Interrupt dispatcher for clock interrupts (x86 version)
 *------------------------------------------------------------------------
 */

#include <icu.s>

        .data

        .extern cb_func

        .text
        .globl  clkdisp         # Clock interrupt dispatcher
clkdisp:
        pushal                  # Save general-purpose registers (eax, ecx, ..., edi)
        pushl   %eax            # Reserve space for cbfunc
        cli                     # Disable further interrupts
        movb    $EOI, %al       # Reset interrupt
        outb    %al, $OCW1_2

        call    clkhandler      # Call high level handler

        cmpl    $1, flag
        jne     out

        movl    cb_func, %eax   # Move cb_func to eax
        movl    %eax, 32(%esp)  # Store cb_func on the stack (after all general-purpose registers)

        # Save the original return address (origret)
        addl    $36, %esp       # Add 36 to account for cb_func
        movl    (%esp), %edx
        movl    %edx, 16(%esp)
        movl    %eax, (%esp)
        subl    $36, %esp       # Subtract 36 to revert back to the original stack pointer

        movl    $0, flag        # Reset the flag back to 0
        sti                     # Restore interrupt status
        popl    %eax            # Pop cbfunc
        popal                   # Restore general-purpose registers
        iret                    # Return from interrupt

out:
        movl    $0, flag        # Reset the flag back to 0
        sti                     # Restore interrupt status
        popl    %eax            # Pop cbfunc
        popal                   # Restore general-purpose registers
        iret                    # Return from interrupt