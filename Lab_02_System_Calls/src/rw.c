#include<unistd.h>
#include<stdio.h>

// in simple words it takes ( read )  from  user and   display stdout
int main()
{
	ssize_t r ,w; // r bytes read , w bytes writte
	char b[30];
	printf("Reading input... plz enter up to 30 chr.\n");
	r=read(0,b,30);
	if(r < 0){
		perror("read failed");
	}
	printf("\n");
	printf("Result\n");
	printf("\n");

	w = write(1,b,r);
	if(w < 0){
		perror("write failed");
	}

	printf("total len is :%ld\n",w); // bytes written; 
return 0;
}

