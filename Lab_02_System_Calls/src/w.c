
#include <unistd.h>
#include <stdio.h>
int main(){
	int n;
	char buf[29] = "helo my name is Fida Hussain\n";
	n =write(1,buf,29);
	if(n < 0){ // checking if write failed
		perror("write error");
	}
	printf("actual bytes writen: %d\n",n);
return 0;
}
