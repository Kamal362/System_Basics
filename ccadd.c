#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/file.h>
#include <sys/stat.h>
#include "cc.h"

int 
main(int argc, char *argv[]){
	CComp newcomp;
	FILE *fp;
	int fd;  // file descriptor
	int next_id;
	int arg_start; //starting index
	struct stat st;


	// checking for correct number of arguements
	if(argc == 8 && strcmp(argv[1], "-a") == 0) {
		arg_start = 2;
		newcomp.id = -1;

	}
	else if (argc == 8) {
		newcomp.id = atoi(argv[1]);
		arg_start = 2;
	}
	else{
		fprintf(stderr,  "Usage: %s {id | -a} ccadd id name make cpu mem desc \n", argv[0]);
		fprintf(stderr, "id: please specify item number\n");
                fprintf(stderr, " -a: Auto-assign next available item number\n");

                exit(1);
	}

       
	fp = fopen("ccdb", "r+b"); // r+ read and maintain the file if exist
	if(fp == NULL){
		fp = fopen("ccdb", "w+b");
		if(fp == NULL) {
			perror("db open");
			exit(2);
			
		}
	}

	
	// locking file before adding item
	fd = fileno(fp);
	if(flock(fd, LOCK_EX) == -1) {
		perror("flock");
		fclose(fp);
		exit(3);
	
	}

	// To Determine the ID to use
	if(newcomp.id == -1) {
		if(fstat(fd, &st) == -1) {
			perror("fstat");
			flock(fd, LOCK_UN);
			fclose(fp);
			exit(4);
		}
		// To calculate the next ID
		if(st.st_size == 0){
			next_id = 0; // which is the first record in the db
		}
		else {
			next_id = st.st_size / sizeof(CComp);
		}

		newcomp.id = next_id; 
		printf("Auto-assigning ID: %d\n", next_id);
	}

	// Fill struct fields 
	//newcomp.id = atoi(argv[1]);   
	strncpy(newcomp.name, argv[arg_start], NAMELEN - 1);
	newcomp.name[NAMELEN - 1] = '\0';

	strncpy(newcomp.make, argv[arg_start + 1], MAKELEN - 1);
	newcomp.make[MAKELEN - 1] = '\0';

	strncpy(newcomp.cpu, argv[arg_start + 2], CPULEN - 1);
	newcomp.cpu[CPULEN - 1] = '\0';

	strncpy(newcomp.memory, argv[arg_start + 3], MEMLEN - 1);
	newcomp.memory[MEMLEN - 1] = '\0';

	newcomp.year = atoi(argv[arg_start + 4]);

	strncpy(newcomp.desc, argv[arg_start + 5], DESCLEN - 1);
	newcomp.desc[DESCLEN - 1] = '\0';
	
	
	// seek and write the record at a relative position 
	fseek(fp, newcomp.id * sizeof(CComp), SEEK_SET);
	fwrite(&newcomp, sizeof(CComp), 1, fp);
	fclose(fp);

	// unlocking and closing of the file 
	flock(fd, LOCK_UN);
	fclose(fp);


	printf("Computer ID %d is added successfully!\n", newcomp.id);
	return 0;
}
