#include<unistd.h>
#include<sys/stat.h>
#include<sys/types.h>
#include<fcntl.h>
#include<stdio.h>
int main()
{
	char buf[100];
	int fd,fd1; // file descriptors
	off_t pos;   //offset position
	ssize_t w, r; // signed bytes counts

	// now open sorce file in read only mode
	fd = open("source.txt",O_RDONLY);
	if(fd < 0){
		perror("open failed");
		return 1;
	}
	// move file offset (pointer ) to byte 28
	pos = lseek(fd, 28, SEEK_SET); // skip fisrt line.
	if(pos < 0){
		perror("lseek failed");
		close(fd); // close the fd mean source file.
		return 1;
	}
	printf("lseek position is : %ld\n",(long)pos);
	//read up to 34 ( 2nd line)  bytes from new offest position.
	r = read(fd, buf , 34);
	if(r < 0){
		perror("read failed");
		close(fd);
		return 1;
	}
	// target.txt file in write only mode and append the new data to the end.
	fd1 = open("target.txt",O_WRONLY|O_APPEND); // i already created this file. thats why iam not using O_CREAT  & permissions 
	if(fd1 < 0){
		perror("target file open failed");
		close(fd); // closing source file fd.
		return 1;
	}
	// now write read bytes into target.txt file
	w = write(fd1, buf, r); // r is read ssize_t bytes
	if(w < 0){
		perror("target write failed");
		close(fd);
		close(fd1);// close both files'
		return 0;
	}
	if(write(fd1,"\n",1) <0){ //  add newline at the end of data 
		perror("newline write failed");
		close(fd);
		close(fd1);
		return 1;
	}

	printf("bytes write in target.txt file :%ld\n",(long)w);
	printf("all done...\n");
	// close both files.
	close(fd);
	close(fd1);

 	return 0;
}
