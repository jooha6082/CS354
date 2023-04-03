/*  main.c  - main */

#include <xinu.h>
#include <stdio.h>

process	main(void)
{
    
    	// kprintf("\nHello World!\n");
    	// kprintf("\nI'm the first XINU app and running function main() in system/main.c.\n");
    	// kprintf("\nI was created by nulluser() in system/initialize.c using create().\n");
    	// kprintf("\nMy creator will turn itself into the do-nothing null process.\n");
    	// kprintf("\nI will create a second XINU app that runs shell() in shell/shell.c as an example.\n");
    	// kprintf("\nYou can do something else, or do nothing; it's completely up to you.\n");
    	// kprintf("\n...creating a shell\n");
	/* Run the Xinu shell */
	resume(create(shell, 8192, 50, "shell", 1, CONSOLE));

	// test divzero1, divzero2
	// int r, s = 5;
	// r = s/0;

	// test inline assembly
	int r, s =5;
	asm("int $0");


	// childrennum and xchildrennum
    // pid32 pid = getpid(); // Get the current process ID
    // int child_count = childrennum(pid); // Call the system call

    // if (child_count == SYSERR) {
    //     kprintf("Error: invalid PID\n");
    // } else {
    //     kprintf("Number of children of process %d: %d\n", pid, child_count);
    // }
	// int child_count1 = xchildrennum(pid);
    // if (child_count1 == SYSERR) {
    //     kprintf("Error: invalid PID\n");
    // } else {
    //     kprintf("From xchildrennum %d: %d\n", pid, xchildrennum(pid));
    // }



	// chprio and xchprio
	// pid32 pid1 = create(childproc, 1024, 20, "childproc", 0); 
    // kprintf("Process %d has priority %d\n", pid1, getprio(pid1)); 
    // chprio(pid1, 30); 
    // kprintf("Process %d now has priority %d\n", pid1, getprio(pid1)); 

    // pid32 childpid = create(childproc, 1024, 20, "child", 0);
    // pri16 initialprio = getprio(childpid);
    // kprintf("Child process initial priority: %d\n", initialprio);  
    // xchprio(childpid, 30);
    // pri16 newprio = getprio(childpid);
    // kprintf("Child process new priority: %d\n", newprio);


	// sleepms and xsleepms
	// kprintf("Going to sleep for 2 seconds\n");
    // sleepms(2000);
    // kprintf("Waking up from sleep\n");

    // kprintf("Creating delaytest process...\n");
    // resume(create(delaytest, 1024, 20, "delaytest", 0));


	// kill and xkill
	// kill(5);
	
	// xkill(5);

	recvclr();


	// /* Wait for shell to exit and recreate it */

	while (TRUE) {
	 	receive();
	 	sleepms(200);
	 	kprintf("\n\nMain process recreating shell\n\n");
	 	resume(create(shell, 4096, 20, "shell", 1, CONSOLE));
	}
	return OK;
    
}

// test functions for system calls
// void chprocess(void)
// {
//     while (TRUE) {
//         // Do something
//     }
// }
// void childproc(void)
// {
//     while (TRUE) {
//         // Do something
//     }
// }

// process delaytest(void)
// {
//     kprintf("Starting delaytest...\n");
//     int32 ms = 5000;
//     kprintf("Delaying for %d ms...\n", ms);
//     xsleepms(ms);
//     kprintf("Resuming execution after delay...\n");
// }

