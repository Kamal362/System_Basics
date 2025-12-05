#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <unistd.h>
#include "cc.h"


int main(int argc, char *argv[]) {
	FILE *fp;
	CComp computer;
	CComp empty_record;
	int id, fd; 

	if(argc != 2){
		fprintf(stderr, "Usage: %s id\n", argv[0]);
		exit(1);
	}

	id = atoi(argv[1]);

	//let's open the db file 
	fp = fopen("ccdb", "r+b");
	if(fp == NULL){
		perror("db open");
		exit(2);
	}

	// applying lock 
	fd = fileno(fp);
	if(flock(fd, LOCK_EX) == -1){
		perror("flock");
		fclose(fp);
		exit(3);
	}

	// Try to read the record to verify it exists

        fseek(fp, id * sizeof(CComp), SEEK_SET);

	size_t n = fread(&computer, sizeof(CComp), 1, fp);
	if(n !=1 ) {
		fprintf(stderr, "Error: No record found with ID %d\n", id);
		flock(fd, LOCK_UN);
		fclose(fp);
		exit(4);
	}

	// check if record is already empty/deleted 
	if(computer.name[0] == '\0') { 
		fprintf(stderr, "ERROR: Record with ID %d is already deleted\n", id);
		flock(fd, LOCK_UN);
		fclose(fp);
		exit(5);
	}

	// Display the remaining records with their current positions 
	printf("Deleting Computer\n");
	printf("---------------------------------------------\n");
	printf("ID: %d\n", computer.id);
	printf("Name: %s\n", computer.name);
	printf("Make: %s\n", computer.make);
	printf("CPU: %s\n", computer.cpu);
	printf("Memory: %s\n", computer.memory);
	printf("Year: %d\n", computer.year);
	printf("Description: %s\n", computer.desc);
	printf("----------------------------------------------\n");

	// create an empty record
	memset(&empty_record, 0, sizeof(CComp));
	fseek(fp, id * sizeof(CComp), SEEK_SET);
	fwrite(&empty_record, sizeof(CComp), 1, fp);

	//unlocking and closing of file 
        flock(fd, LOCK_UN);
	fclose(fp);

	printf("Computer with ID %d deleted successfully!\n", id);
	return 0;
}
 
