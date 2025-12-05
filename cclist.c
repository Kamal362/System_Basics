#include <stdio.h>
#include <stdlib.h>
#include "cc.h"
#include <sys/file.h>
#include <unistd.h>


int main(){
	FILE *fp;
	CComp computer;
	//int index;
	int fd;     // file descriptor
        int counter = 0; 

	fp = fopen("ccdb", "r");
	if(fp == NULL){
		fprintf(stderr, "DB file 'ccdb' not found");
		fprintf(stderr, "Please add record first");
		exit(1);
	}

	//let's apply shared lock 
	fd = fileno(fp);
	if(flock(fd, LOCK_SH) == -1) {
		perror("flock");
		fclose(fp);
		exit(2);
	}


	printf("-----------------------------------------------\n");
        printf(" Here Are All Computers in your Database\n");
	printf("-----------------------------------------------\n");

        //index = 1;
	//fseek(fp, sizeof(CComp), SEEK_SET);
	while(fread(&computer, sizeof(CComp), 1, fp) == 1) {
	     if(computer.name[0] != '\0'){
		     //printf("---------------------------------------\n");
		     printf("ID: %d\n", computer.id);
		     printf("Name: %s\n", computer.name);
		     printf("Make: %s\n", computer.make);
		     printf("CPU: %s\n",  computer.cpu);
		     printf("Memory: %s\n", computer.memory);
		     printf("Year: %d\n", computer.year);
		     printf("Description: %s\n", computer.desc);
	             printf("---------------------------------------\n");
	             counter++;
	     }
	    //index++;
		
	}

	printf("Total Active Records: %d\n", counter);

	// unlocking and closing of file 
	flock(fd, LOCK_UN);
	fclose(fp);

	return 0;
}
