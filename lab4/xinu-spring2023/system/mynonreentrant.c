#include <xinu.h>

static int global_counter = 0;

void mynonreentrant(void) {
    int i;
    int local_counter = global_counter;

    for (i = 0; i < 100000; i++) {
        local_counter++;
    }

    global_counter = local_counter;
}