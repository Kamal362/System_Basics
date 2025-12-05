#include <stdio.h>
#include <string.h>

int main(){
	char s1[20] = "Ama";
	char s2[20] = "Ama";

	if(strcmp(s1,s2) == 0)
		printf("Both strings are the same\n");
	else
		printf("Not the same\n");

	return 0;
}

