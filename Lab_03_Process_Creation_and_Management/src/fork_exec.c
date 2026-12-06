#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>

int main()
{
	pid_t pid = fork();
	if(pid < 0){
		perror("fork failed");
		return 1;
	}
	if(pid == 0){
		//  child block replace process image with 'cat' cmd to read lab3.txt
		printf("child Process PID = %ld | reading file lab3.txt\n",(long)getpid());
		printf("\n");
		execlp("cat","cat","lab3.txt",NULL);
		// runs only if execlp  fails
		printf("execlp failed\n");
		return 1;
	}else{
		/// parent block waits for child p to finish execution
		wait(NULL);
		printf("\n");
		printf("parent process PID = %ld : child finished reading file, exiting \n",(long)getpid());
	}return 0;
}
