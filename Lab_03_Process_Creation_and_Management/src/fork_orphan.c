#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<stdlib.h>

int main()
{
	pid_t pid = fork();

	if(pid < 0){
		perror("fork failed");
		return 1;
	}
	else if(pid == 0){
		// child stays alive  while parent exit early
		printf("child  process started  PID = %ld  |intial  PPID = %ld\n",(long)getpid(),(long)getppid());
		//  sleep 12 seconds chlid P
		sleep(12);
		printf("child process awake  PID = %ld | new PPID orphan = %ld\n",(long)getpid(), (long)getppid());
		// chiled P finished
		printf("Child P finished\n");

	}else{
		// parent block , parents exits immediately  so child P becomes an Orphan
		printf("Parent process running PID = %ld | chid PID = %ld\n",(long)getpid(),(long)pid);
		printf("parent process exiting ...... now \n");
		exit(0);
	}
	return 0;
} 
