#include <stdio.h>
#include <stdlib.h>
#include <sys/file.h>
#include <unistd.h>
#include "cc.h"

int main(int argc, char *argv[]){
    FILE *fp;
    CComp computer;
    int fd;
    int count = 0;
    int year_start, year_end;
    int temp;

    if(argc != 3) {
        fprintf(stderr, "Usage: %s year_start year_end\n", argv[0]);
        fprintf(stderr, "Searches for computers within the specified year range (inclusive)\n");
        exit(1);
    }

    year_start = atoi(argv[1]);
    year_end = atoi(argv[2]);

    // Swap if user provided years in reverse order
    if(year_start > year_end) {
        temp = year_start;
        year_start = year_end;
        year_end = temp;
    }

    // Validate year range
    if(year_start < 1900 || year_end > 2100) {
        fprintf(stderr, "Error: Year range must be between 1900 and 2100\n");
        exit(2);
    }

    // Open database file for reading
    fp = fopen("ccdb", "rb");
    if(fp == NULL){
        fprintf(stderr, "Error: Database file 'ccdb' not found.\n");
        fprintf(stderr, "Please add records using ccadd first.\n");
        exit(3);
    }

    // Get file descriptor and acquire shared lock
    fd = fileno(fp);
    if(flock(fd, LOCK_SH) == -1){
        perror("flock");
        fclose(fp);
        exit(4);
    }

    printf("-----------------------------------------------\n");
    printf("  Computers from Year %d to %d\n", year_start, year_end);
    printf("-----------------------------------------------\n");

    // Read and search all records
    while(fread(&computer, sizeof(CComp), 1, fp) == 1) {
        // Skip deleted records (empty name)
        if(computer.name[0] == '\0'){
            continue;
        }

        // Check if computer's year is within the specified range
        if(computer.year >= year_start && computer.year <= year_end) {
            printf("---------------------------------------\n");
            printf("ID: %d\n", computer.id);
            printf("Name: %s\n", computer.name);
            printf("Make: %s\n", computer.make);
            printf("CPU: %s\n", computer.cpu);
            printf("Memory: %s\n", computer.memory);
            printf("Year: %d\n", computer.year);
            printf("Description: %s\n", computer.desc);
            //printf("---------------------------------------\n");
            count++;
        }
    }

    if(count == 0) {
        printf("\nNo computers found in year range %d-%d\n", year_start, year_end);
    } else {
        printf("\nTotal computers found: %d\n", count);
    }

    // Unlock and close
    flock(fd, LOCK_UN);
    fclose(fp);
    
    return 0;
}
