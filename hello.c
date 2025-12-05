#include <stdio.h>

void sayHi();

int main (){
	//printf("Hello world\n");
	sayHi();
	return 0;
};

void sayHi(){
	char name[100];
	printf("What is your name: ");
	scanf("%s", name);
	printf("%s, Welcome to our Program /n", name);
}
