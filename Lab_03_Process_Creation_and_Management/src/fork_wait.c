#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/wait.h>

int main()
{
	pid_t pid = fork();

	if(pid < 0){
		perror("fork failed");
		return 1;
	}
	else if(pid == 0){
		// child Process runs for 5 sec then exits
		printf("child P is running  PID = %ld | PPID = %ld\n",(long)getpid(),(long)getppid());
		sleep(5); // sleep 5 seconds
		printf("\n");
		printf("child P is finished and exiting .\n");
		exit(0);
	}
	else{
		//parent waits for child to finished , prevent zombie
		printf("perent waiting for child , PID = %ld | child  PID = %ld\n",(long)getpid(),(long)pid);
		wait(NULL); // wait child terminate  , NULL ignores the child exit status
		printf("parent resumed after child finished , so No zombie created \n");
	}
	return 0;
}
