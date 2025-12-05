#include <stdio.h>
#include <stdlib.h>

int main(){

	// variables in c
	//int *age = (int*) malloc(sizeof(int));
	//char *name = (char*) malloc(sizeof(char));

	int age = 0;
	char name[100];

	printf("Please Enter your name: ");
	scanf("%s", name);
	//fflush(stdin);
	printf("please Enter your Age: ");
	scanf("%d", &age);

        

        printf("Welcome %s, you are now %d years old\n", name,age);
	//printf("Hello, World\n");
	
	return 0;
}


