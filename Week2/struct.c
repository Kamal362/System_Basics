#include <stdio.h>
#include <string.h>



struct Phone {
	int id;
	char name[100];
	char type[100];
} phone;

void getPhone( struct phone *p);


void funct();

int main(){
       
	getPhone(&phone);

	//phone.id = 10;
	//strcpy(phone.name, "Iphone12 promax");
	//strcpy(phone.type, "Apple");

/*	printf("Phone ID: %d\n", phone.id);
	printf("Phone Name: %s\n", phone.name);
	printf("Phone Type: %s\n", phone.type);
*/	
	return 0;
};

void getPhone(struct phone *p){
	p->id = 1;
	strcpy(p->name, "Iphone12");
	strcpy(p->type, "Apple");
	printf("New Phone set\n");
};


void funct(){
	printf("This is just a function\n");
};

