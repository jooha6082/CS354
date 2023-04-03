/*  main.c  - main */

#include <xinu.h>
extern int msclkcounter1;
extern int msclkcounter2;
//extern int addtwo(int, int);
extern int multhree(int, int, int);
extern int testmulthree(int, int, int);

process	main(void)
{

		//kprintf("\naddtwo %d\n", addtwo(3,5));
		//kprintf("QQmintwo %d\n", mintwo(3,5));
		//kprintf("mintwo %d\n", mintwo(5,3));
	//kprintf("\ntestmulthree: %d\n", testmulthree(3,4,5));
	//kprintf("\nmulthree: %d\n", multhree(3,4,5));

    kprintf("\nExecuting main() by test process: %d\n", getpid());	

	//recvclr();
	//resume(createmod(shell, 7, 8192, 23, "shell", 1, CONSOLE)); // success case
	//resume(createmod(shell, 0, 8192, 50, "shell", 1, CONSOLE)); // 0 case
	//resume(createmod(shell, 1, 8192, 50, "shell", 1, CONSOLE)); // if it runs case

	//resume(create(sndA, 1024, 20, "process 1", 0));
	//resume(create(sndB, 1024, 20, "process 2", 0));
	// kprintf("\nMSCLKCOUNTER1: %d", msclkcounter1);
	// kprintf("\nMSCLKCOUNTER2: %d", msclkcounter2);
	// kprintf("\nMSCLKCOUNTER1: %d", msclkcounter1);
	// kprintf("\nMSCLKCOUNTER2: %d", msclkcounter2);
	// kprintf("\nMSCLKCOUNTER1: %d", msclkcounter1);
	// kprintf("\nMSCLKCOUNTER2: %d", msclkcounter2);



	/* Wait for shell to exit and recreate it */

	//  while (TRUE) {
	//  	receive();
	//  	sleepms(200);
	//  	kprintf("\n\nMain process recreating shell\n\n");
	//  	resume(create(shell, 4096, 20, "shell", 1, CONSOLE));
	// }
	return OK;
    
} 

void sndA(void) {
	while(1) 
		kputc('A');
}

void sndB(void) {
	while(1)
		kputc('B');
}