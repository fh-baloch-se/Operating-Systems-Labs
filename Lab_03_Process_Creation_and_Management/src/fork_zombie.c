#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>

int main()
{
	pid_t pid = fork();
	if(pid < 0){
		perror("fork failed");
		return 1;
	}
	else if(pid == 0){
		// child process block , exits immediately bcz using exit(0)
		printf("child process started : PID = %ld , PPID = %ld\n",(long)getpid(),(long)getppid());
		printf("child Process exiting, now becomes zombie \n");
		exit(0);
	}else{
	// parent sleeps  without calling wait
		printf("parent process running PID = %ld , child PID = %ld\n",(long)getpid(),(long)pid);
		printf("parent sleeping for 15 seconds\n");
		sleep(15);
		printf("parent process finished.\n");
	}
	return 0;
}
