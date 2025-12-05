#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/file.h>
#include <unistd.h>
#include "cc.h"

char *stristr(const char *haystack, const char *needle);

int main(int argc, char *argv[]){
    FILE *fp;
    CComp computer;
    int fd;
    int count = 0;
    char *search_string;

    if(argc != 2) {
        fprintf(stderr, "Usage: %s search_string\n", argv[0]);
        fprintf(stderr, "Searches for substring in maker, model, or description\n");
        exit(1);
    }

    search_string = argv[1];

    // Open database file for reading
    fp = fopen("ccdb", "rb");
    if(fp == NULL){
        fprintf(stderr, "Error: Database file 'ccdb' not found.\n");
        fprintf(stderr, "Please add records using ccadd first.\n");
        exit(2);
    }

    // Get file descriptor and acquire shared lock
    fd = fileno(fp);
    if(flock(fd, LOCK_SH) == -1){
        perror("flock");
        fclose(fp);
        exit(3);
    }

    printf("---------------------------------------------------\n");
    printf("  Search Results for: \"%s\"\n", search_string);
    printf("---------------------------------------------------\n");

    // Read and search all records
    while(fread(&computer, sizeof(CComp), 1, fp) == 1) {
        // Skip deleted records (empty name)
        if(computer.name[0] == '\0'){
            continue;
        }

        // Check if search string is found in name, make, or description
        // Using custom case-insensitive search
        if(stristr(computer.name, search_string) != NULL ||
           stristr(computer.make, search_string) != NULL ||
           stristr(computer.desc, search_string) != NULL) {
            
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
        printf("\nNo matches found for \"%s\"\n", search_string);
    } else {
        printf("\nTotal matches found: %d\n", count);
    }

    // Unlock and close
    flock(fd, LOCK_UN);
    fclose(fp);
    
    return 0;
}

// Case-insensitive substring search function
char *stristr(const char *haystack, const char *needle) {
    if(!*needle) return (char *)haystack;
    
    for(; *haystack; haystack++) {
        if(tolower((unsigned char)*haystack) == tolower((unsigned char)*needle)) {
            const char *h = haystack;
            const char *n = needle;
            
            while(*h && *n && tolower((unsigned char)*h) == tolower((unsigned char)*n)) {
                h++;
                n++;
            }
            
            if(!*n) return (char *)haystack;
        }
    }
    return NULL;
}

