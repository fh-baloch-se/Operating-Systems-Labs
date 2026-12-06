#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>

int main(){
	char buf[60];
	ssize_t w, r;
	off_t pos;

	int fd;
	fd = open("lab2.txt",O_RDONLY);
	if(fd < 0){
		perror("open failed");

	}
	//1. SEEK_SET  skip 10 char then read 10 
	pos = lseek(fd, 10, SEEK_SET); // skip first 10 bytes 
	if(pos < 0){
		perror("lseek SEEK_SET  failed");
		close(fd);
		return 1;
	}
	r = read(fd, buf, 10);
	if(r < 0){
		perror("1.read failed");
		close(fd);
		return 1;
	}

	w = write(1, buf, r);
	if(w <0){
		perror("1.write failed");
		close(fd);
		return 1;
	}


	//2. SEEK_CUR  skip 5 char then read 10
	pos = lseek(fd, 5, SEEK_CUR) ; // skip cuRRENT 5 bytes 
	if(pos < 0){
		perror("lseek SEEK_CUR  failed");
		close(fd);
		return 1;
	}
	r = read(fd, buf, 10);
	if(r < 0){
		perror("2.read failed");
		close(fd);
		return 1;
	}

	w = write(1, buf, r);
	if(w <0){
		perror("2.write failed");
		close(fd);
		return 1;
	}

	//3. SEEK_END  go to 7 ( for newline) bytes before and then skip the new line and read 6 
	pos = lseek(fd, -7, SEEK_END) ; 
	if(pos < 0){
		perror("lseek SEEK_END  failed");
		close(fd);
		return 1;
	}
	r = read(fd, buf,7);
	if(r < 0){
		perror("3.read failed");
		close(fd);
		return 1;
	}

	w = write(1, buf, r);
	if(w <0){
		perror("3.write failed");
		close(fd);
		return 1;
	}


	return 0;
}
