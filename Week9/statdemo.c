#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int 
main(int argc, char *argv[]){
	struct stat filedata;
  
	// how to get meta data of a file in c.
	stat(argv[1], &filedata);
	printf("Inode: %ld\n", filedata.st_ino);
	printf("Mode: 


		// ...


