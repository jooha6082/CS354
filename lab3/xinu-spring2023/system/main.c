/*  main.c  - main */

#include <xinu.h>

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

	// recvclr();
	// resume(create(shell, 8192, 50, "shell", 1, CONSOLE));

    // 3
	// kprintf("cpu usage: %d\n", cpuusage(getpid()));
	// sleep(3);
	// kprintf("cpu usage: %d\n", cpuusage(getpid()));
    // while (1) {
    //     //kprintf("%d\n", currcpu);
    //     if (currcpu >= 1000) {
    //         break;
    //     }
    // }
    // kprintf("cpu usage: %d\n", cpuusage(getpid()));
	// kprintf("%d\n", currcpu);

    //3.2
    //current
    // pid32 pid = getpid();
    // printf("Process %d started\n", pid);
    // sleepms(1000);
    // int avg_response_time = responsetime(pid);
    // printf("Process %d average response time: %d msec\n", pid, avg_response_time);
    // //never ready
    // pid32 pid1 = getpid();
    // printf("Process %d started\n", pid);
    // int avg_response_time1 = responsetime(pid1);
    // printf("Process %d average response time: %d msec\n", pid1, avg_response_time1);
    // //ready but not current
    // pid32 pid2 = getpid();
    // printf("Process %d started\n", pid2);
    // pid32 pid3 = create(emptyfunction, 1024, 20, "process3", 0);
    // printf("Process %d created process %d\n", pid2, pid3);
    // int retval = wait(pid3);
    // printf("Process %d waited for process %d, returned %d\n", pid2, pid3, retval);
    // int avg_response_time2 = responsetime(pid3);
    // printf("Process %d average response time for process %d: %d msec\n", pid2, pid3, avg_response_time2);
    
    
    

    // 4
    // pid32 pid1, pid2;
    // uint32 resp1, resp2;
    // pid1 = create(proc1, 4096, 10, "proc1", 0);
	// sleepms(1000);
    // pid2 = create(proc2, 4096, 10, "proc2", 0);
    // resume(pid1);
    // resume(pid2);
    // sleepms(1000);
    // resp1 = responsetime(pid1);
    // resp2 = responsetime(pid2);
    // kprintf("\nProcess 1 response time: %dms\n", resp1);
    // kprintf("Process 2 response time: %dms\n", resp2);

    // 4 - A
    //int i, pid;
    // for (i = 0; i < 6; i++) {
    //     pid = create(cpubnd, 1024, 10, "cpubnd", 0);
    //     resume(pid);
    // }
    // kill(getpid());

    // 4-B
    // pid32 pid;
    // int i;
    // for (i = 0; i < 6; i++)
    // {
    //     pid = create(iobnd, 1024, 20, "iobnd", 0);
    //     resume(pid);
    // }

    // 4-C
    // int i;
    // pid32 pid;
    // for (i = 0; i < 6; i++) {
    //     if (i < 3) {
    //         pid = create(cpubnd, 4096, 15, "cpubnd", 0);
    //         resume(pid);
    //     } else {
    //         pid = create(iobnd, 4096, 15, "iobnd", 0);
    //         resume(pid);
    //     }
    // }
    // kill(getpid());

    //4-D
    // int i;
    // for (i = 0; i < 2; i++) {
    //     resume(create(cpubnd, 1024, 20, "CPU Process", 0));
    //     sleepms(50);
    // }
    // for (i = 0; i < 2; i++) {
    //     resume(create(iobnd, 1024, 30, "I/O Process", 0));
    //     sleepms(50);
    // }
    // resume(create(chameleon, 1024, 25, "Chameleon Process", 0));
    // for (i = 0; i < 5; i++) {
    //     receive();
    // }



	/* Wait for shell to exit and recreate it */

	// while (TRUE) {
	// 	receive();
	// 	sleepms(200);
	// 	kprintf("\n\nMain process recreating shell\n\n");
	// 	resume(create(shell, 4096, 20, "shell", 1, CONSOLE));
	// }
	return OK;
    
}

void proc1() {
    int i, j;
    for (i = 0; i < 999990000000; i++) {
        for (j = 0; j < 10000; j++) {

        }
    }
}

void proc2() {
    int i, j;
    for (i = 0; i < 1000000; i++) {
        for (j = 0; j < 1000; j++) {
        }
        if (i % 100 == 0) {
            yield();
        }
    }
}

void process1() {
    int i;
    for (i = 0; i < 400000000; i++);
}

void process2() {
    int i;
    for (i = 0; i < 250000000; i++);
}

void process3() {
    int i;
    for (i = 0; i < 300000000; i++);
}

void emptyfunction(void)
{
    printf("Process %d started\n", getpid());
    sleepms(1000);
    printf("Process %d exiting\n", getpid());
}