#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>

int main()
{
	pid_t pid = fork();  // creating new child process

	if(pid < 0){
		perror("fork failed");
		return 1;
	}
	else if(pid == 0){ // this is child process block
		printf("child process is running : PID = %ld | Parent Pid (PPID) = %ld\n",(long)getpid(),(long)getppid());
		printf("child process finished.\n");
	}
	else{
	// parent block
		printf(" parent process is running  PID = %ld | child PID = %ld\n",(long)getpid(),(long)pid);
		printf(" Parent terminated\n");
	}
	return 0;
}


