#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include "cc.h"


int 
main(void){
	FILE *fp;
	struct stat st;
	int records;

	// let's open the file 
	fp = fopen("ccdb", "rb");
	if(fp == NULL){
		perror("fopen");
		exit(1);
	}

	// let's digest the file to get the metadata
	if(fstat(fileno(fp), &st) == -1){
			perror("fstat");
			fclose(fp);
			exit(2);
	}

	fclose(fp);

        // displaying file info.
	printf("-------------------------------------\n");
        printf("Our DB file: ccdb\n");
        printf("File Size: %ld bytes\n", (long) st.st_size);
        printf("Records	Size: %zu bytes\n", sizeof(CComp));
	printf("Total Records: %d\n", st.st_size / sizeof(CComp));
	printf("Last Modified: %s\n",ctime(&st.st_mtime));
	printf("Last Accessed: %s\n",ctime(&st.st_atime));
	printf("File Permission: %0 (octal)\n", st.st_mode & 0777);
	printf("Owner UID: %d\n", st.st_uid);
        printf("Group GID: %d\n", st.st_gid);

     return 0;
}	     

