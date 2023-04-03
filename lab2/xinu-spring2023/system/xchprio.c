#include <xinu.h>
#include <syscalls.h>

syscall xchprio(pid32 pid, pri16 newprio)
{
    int ret;

    asm("movl %1, %%eax\n\t" 
        "movl %2, %%ebx\n\t" 
        "movl %3, %%ecx\n\t"
        "int $46\n\t"
        "movl %%eax, %0\n\t"
        : "=r"(ret)
        : "i"(SYSCHPR), "r"((long)pid), "r"((long)newprio)
        : "%eax", "%ebx", "%ecx");

    return (syscall)ret;
}
