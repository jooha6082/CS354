/*  main.c  - main */

#include <xinu.h>

sid32 print_sem; 
void (*child_callback)(void) = NULL;
// Global variable to store child PID
pid32 z;

process	main(void)
{

    //********Testing 3
    // pid32 parent_pid;
    // parent_pid = create(parent, 1024, 20, "Parent process", 0);
    // resume(parent_pid);
    // kprintf("PID OF PARENT: %d\n", parent_pid);


    // //********Testing 4  
    kprintf("Main process started.\n");

    if (cbchildregister(&childcb) == SYSERR) {
        kprintf("Callback function registration failed.\n");
        exit();
    }

    // Spawn child process and remember child PID in global variable z.
    z = create(abc, 1024, 20, "child", 0, NULL);
    kprintf("Child process created with PID: %d\n", z);
    resume(z);

    // Then perform other tasks: does not call childcb() nor xchildwait().
    // Example: loop 10 times with a sleep duration of 1 second.
    int count = 0;
    while (count < 10) {
        sleepms(1000);
        kprintf("Main process is still running, loop count: %d\n", count);
        count++;
    }

    kprintf("Main process is done.\n");
    return OK;
}

void abc(void) {
    kprintf("Child process %d is running.\n", getpid());
    sleepms(5000);
    kprintf("Child process %d will now exit.\n", getpid());
}

// Child callback function
void childcb() {
   int x;
   x = xchildwait(1, z);
   kprintf("Child process %d has terminated.\n", x);
}



void child_process(void) {
    // //blocking
    // wait(print_sem);
    // kprintf("Child process with PID %d started\n", getpid());
    // signal(print_sem);
    // sleepms(5000);
    // wait(print_sem);
    // kprintf("Child process with PID %d finished\n", getpid());
    // signal(print_sem);

        //non-blocking
    kprintf("Child process with PID %d started\n", getpid());
    int i;
    
    for(i = 0; i < 100000; i++){

    }
    kprintf("Child process with PID %d finished with i=%d", getpid(), i);
}

void parent(void) {


    // pid32 child_pid;
    // pid32 result;
    // // Create a child process
    // child_pid = create((void *)child_process, 1024, 20, "Child process", 0);

    // // Check if the child process was created successfully
    // if (child_pid == SYSERR) {
    //     kprintf("Failed to create the child process\n");
    //     return SYSERR;
    // }

    // // Start the child process
    // resume(child_pid);

    // // Test the blocking mode of xchildwait
    // kprintf("Parent process waiting for child process (blocking mode)...\n");
    // result = xchildwait(0, child_pid);
    // if (result != SYSERR) {
    //     kprintf("Parent process unblocked. Child process with PID %d terminated.\n", result);
    // } else {
    //     kprintf("Error occurred in blocking mode of xchildwait\n");
    // }

    // kprintf("\nParent process is back\n");




    // pid32 child_pid;
    // pid32 result;
    // // Create another child process
    // child_pid = create((void *)child_process, 1024, 20, "Child process 2", 0);
    // if (child_pid == SYSERR) {
    //     kprintf("Failed to create the second child process\n");
    //     return SYSERR;
    // }

    // // Start the second child process
    // resume(child_pid);

    // // Test the non-blocking mode of xchildwait
    // kprintf("Parent process checking child process (non-blocking mode)...\n");
    // result = xchildwait(1, child_pid);
    // while (result == SYSERR) {
    //     kprintf("Child process with PID %d has not terminated yet.\n", child_pid);
    //     sleepms(1000);
    //     result = xchildwait(1, child_pid);
    // }
    // kprintf("Parent process detected that child process with PID %d terminated.\n", result);







    pid32 child_pid;
    int32 result;

    kprintf("Parent process (PID: %d) started.\n", getpid());

    // Create a child process
    child_pid = create(child_process, 1024, 19, "Child Process", 0);
    kprintf("\n PID OF CHILD: %d\n", child_pid);

    if (child_pid == SYSERR) {
        kprintf("Error: Failed to create child process.\n");
        return 1;
    }

    // Resume the child process
    resume(child_pid);

    // Call xchildwait() with non-blocking mode (1) before the child process completes
    result = xchildwait(1, child_pid);
    if (result == SYSERR) {
        kprintf("Child process (1PID: %d) has not completed yet.\n", child_pid);
    } else {
        kprintf("Child process (1PID: %d) has completed.\n", result);
    }

    sleepms(4000);

    // Call xchildwait() with non-blocking mode (1) after the child process completes
    result = xchildwait(1, child_pid);
    if (result == SYSERR) {
        kprintf("Child process (2PID: %d) has not completed yet.\n", child_pid);
    } else {
        kprintf("Child process (2PID: %d) has completed.\n", result);
    }

    kprintf("Parent process (PID: %d) completed.\n", getpid());
}

