#include <xinu.h>

syscall xsleepms(int32 ms)
{
    int ret;

    asm("movl %1, %%eax\n\t"
        "movl %2, %%ebx\n\t"
        "int $46\n\t"
        "movl %%eax, %0\n\t"
        : "=r"(ret)
        : "i"(SYSSLP), "r"((long)ms)
        : "%eax", "%ebx"
    );

    return (syscall)ret;
}