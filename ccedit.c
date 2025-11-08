#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <unistd.h>
#include "cc.h"

// Function to trim newline from fgets input
void trim_newline(char *str) {
    size_t len = strlen(str);
    if(len > 0 && str[len-1] == '\n') {
        str[len-1] = '\0';
    }
}

int 
main(int argc, char *argv[]){
    FILE *fp;
    CComp computer;
    int id;
    int fd;
    char input[256];
    int modified = 0;

    if(argc != 2) {
        fprintf(stderr, "Usage: %s id\n", argv[0]);
        fprintf(stderr, "Edit the computer record with the specified ID\n");
        exit(1);
    }

    id = atoi(argv[1]);

    // Open database file for reading and writing
    fp = fopen("ccdb", "r+b");
    if(fp == NULL){
        fprintf(stderr, "Error: Database file 'ccdb' not found.\n");
        exit(2);
    }

    // Get file descriptor and acquire exclusive lock
    fd = fileno(fp);
    if(flock(fd, LOCK_EX) == -1){
        perror("flock");
        fclose(fp);
        exit(3);
    }

    // Seek to the record position
    fseek(fp, id * sizeof(CComp), SEEK_SET);
    
    // Try to read the record
    size_t n = fread(&computer, sizeof(CComp), 1, fp);
    if(n != 1){
        fprintf(stderr, "Error: No record found with ID %d\n", id);
        flock(fd, LOCK_UN);
        fclose(fp);
        exit(4);
    }

    // Check if record is deleted
    if(computer.name[0] == '\0'){
        fprintf(stderr, "Error: Record with ID %d is deleted\n", id);
        flock(fd, LOCK_UN);
        fclose(fp);
        exit(5);
    }

    printf("---------------------------------------------------------\n");
    printf("       Editing Computer ID: %d\n", id);
    printf("---------------------------------------------------------\n");
    printf("Press ENTER to keep current value, or type new value\n\n");

    // Edit Name
    printf("Name [%s]: ", computer.name);
    fflush(stdout);
    if(fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        if(strlen(input) > 0) {
            strncpy(computer.name, input, NAMELEN - 1);
            computer.name[NAMELEN - 1] = '\0';
            modified = 1;
        }
    }

    // Edit Make
    printf("Make [%s]: ", computer.make);
    fflush(stdout);
    if(fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        if(strlen(input) > 0) {
            strncpy(computer.make, input, MAKELEN - 1);
            computer.make[MAKELEN - 1] = '\0';
            modified = 1;
        }
    }

    // Edit CPU
    printf("CPU [%s]: ", computer.cpu);
    fflush(stdout);
    if(fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        if(strlen(input) > 0) {
            strncpy(computer.cpu, input, CPULEN - 1);
            computer.cpu[CPULEN - 1] = '\0';
            modified = 1;
        }
    }

    // Edit Memory
    printf("Memory [%s]: ", computer.memory);
    fflush(stdout);
    if(fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        if(strlen(input) > 0) {
            strncpy(computer.memory, input, MEMLEN - 1);
            computer.memory[MEMLEN - 1] = '\0';
            modified = 1;
        }
    }

    // Edit Year
    printf("Year [%d]: ", computer.year);
    fflush(stdout);
    if(fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        if(strlen(input) > 0) {
            computer.year = atoi(input);
            modified = 1;
        }
    }

    // Edit Description
    printf("Description [%s]: ", computer.desc);
    fflush(stdout);
    if(fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        if(strlen(input) > 0) {
            strncpy(computer.desc, input, DESCLEN - 1);
            computer.desc[DESCLEN - 1] = '\0';
            modified = 1;
        }
    }

    // Write the updated record back to the file
    if(modified) {
        fseek(fp, id * sizeof(CComp), SEEK_SET);
        fwrite(&computer, sizeof(CComp), 1, fp);
        printf("----------------------------------------------\n");
        printf("Record ID %d updated successfully!\n", id);
        printf("----------------------------------------------\n");
    } else {
        printf("----------------------------------------------\n");
        printf("No changes made to record ID %d\n", id);
        printf("----------------------------------------------\n");
    }

    // Display the final record
    printf("\nUpdated Record:\n");
    printf("---------------------------------------\n");
    printf("ID: %d\n", computer.id);
    printf("Name: %s\n", computer.name);
    printf("Make: %s\n", computer.make);
    printf("CPU: %s\n", computer.cpu);
    printf("Memory: %s\n", computer.memory);
    printf("Year: %d\n", computer.year);
    printf("Description: %s\n", computer.desc);
    //printf("---------------------------------------\n");

    // Unlock and close
    flock(fd, LOCK_UN);
    fclose(fp);
    
    return 0;
}
