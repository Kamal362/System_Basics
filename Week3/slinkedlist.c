#include <stdio.h>
#include <stdlib.h>


struct Node{
	int data;
	struct Node* next;
};

struct Node* createList(int value);

int main(){

	//let's create a list
	
        //createList(20);
	struct Node* head = createList(30);
	printf("The head has value of: %d\n", head->data);
	free(head);
	return 0;
}

struct Node* createList(int value){
	struct Node* newNode = malloc(sizeof(struct Node));
	newNode->data = value;
	newNode->next = NULL;
	printf("New Node created\n");
	
	return newNode;
}





