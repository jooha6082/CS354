#include <xinu.h> 

syscall xchildrennum(pid32 pid) {

    int ret;
    asm("movl %1, %%eax\n\t"
        "movl %2, %%ebx\n\t"
        "int $46\n\t" 
        "movl %%eax, %0\n\t" 
        : "=r"(ret) 
        : "i"(SYSCHLN), "r"(pid)
        : "%eax", "%ebx"); 

    return (syscall)ret;
    
}