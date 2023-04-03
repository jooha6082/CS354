#include <xinu.h>

void divzero1(void) {
    // int r, s = 5;
    // r = s / 0;
    kprintf("\ndivide-by-zero has occured\n");
    kill(getpid());
}