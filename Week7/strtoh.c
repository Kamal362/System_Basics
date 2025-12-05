#include <stdio.h>
#include <string.h>


int main() {

	char buf[128];
        char *p;

	fgets(buf, 128, stdin);
        p = strtok(buf, " ,\n");
	do {
		printf("Token: %s\n", p);

                p = strtok(NULL, ",\n");
	}while(  p != NULL );
