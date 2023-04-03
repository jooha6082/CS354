#include <xinu.h>

void divzero2(void) {
    static int counter = 0;

    // int r, s = 5;
    // r = s / 0;
    counter++;
    kprintf("\ndivide-by-zero has occured: %d\n", counter);
    if (counter==10) {
        kill(getpid());
    }
}