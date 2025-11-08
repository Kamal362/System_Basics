#include <stdio.h>
#include <stdlib.h>
#include "cc.h"
#include <sys/file.h>
#include <unistd.h>

int 
main(int argc, char *argv[]){
	FILE *fp;
        CComp computer;
	int id, fd;

	if(argc != 2) {
		fprintf(stderr, "Usage: %s ccitem id\n", argv[0]);
		exit(1);

	}

	id = atoi(argv[1]); 

	fp = fopen("ccdb", "rb");
	if (fp == NULL){
		perror("db open");
		exit(2);
          }

	// applying shared lock using the file descriptor
	fd = fileno(fp);
	if(flock(fd, LOCK_SH) == -1){
		perror("flock");
		fclose(fp);
		exit(3);
	}


        // seek to the record
	fseek(fp, id * sizeof(CComp), SEEK_SET);
	

	size_t n = fread(&computer, sizeof(CComp), 1, fp);
	if (n != 1){
		fprintf(stderr, "No record found with ID %d\n", id);
		flock(fd, LOCK_UN);
		fclose(fp);
		exit(4);
	}

	//fclose(fp);

	//Display Computer details 
	printf("********* Computer Datails ***********\n");
	printf("Computer ID: %d\n", computer.id);
	printf("Name: %s\n", computer.name);
	printf("Make: %s\n", computer.make);
	printf("CPU: %s\n", computer.cpu);
	printf("Memory: %s\n", computer.memory);
	printf("Year: %d\n",computer.year);
	printf("Description: %s\n", computer.desc);

	// unlock and close 
	flock(fd, LOCK_UN);
	fclose(fp);

	return 0;

}
