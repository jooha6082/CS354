#include <xinu.h>

syscall xkill(pid32 pid) {
    int ret;
    asm("movl %1, %%eax\n\t"
        "movl %2, %%ebx\n\t"
        "int $46\n\t" 
        "movl %%eax, %0\n\t" 
        : "=r"(ret)
        : "i"(SYSKIL), "r"(pid)
        : "%eax", "%ebx"); 

    return (syscall)ret;
}