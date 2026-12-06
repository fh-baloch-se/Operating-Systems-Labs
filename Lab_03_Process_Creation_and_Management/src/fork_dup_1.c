#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<stdlib.h>

int main()
{
	 // Before fork , only parent process exists

	pid_t pid = fork();// create a duplicate child process
	if(pid < 0){
		perror("fork failed");
		return 1;
	}

	// BOTH parent and child run the code after  fork()  ' HeLlo '  prints twice
	printf("Hello : PID %ld | PPID = %ld\n",(long)getpid(),(long)getppid());



	return 0;
}
