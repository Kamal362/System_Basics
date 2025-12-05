#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//void getString(char* word);
void replaceStr(char word[]);

int main(){

       	char guess_word[100];
	char hidden_word[100] = "apple";
	int trial_times = 3;
	int counter = 1;
        
	replaceStr("Belief");

	while(1){
		printf("Guess the word: ");
		scanf("%s", guess_word);
		if(strcmp(guess_word,hidden_word) == 0){
			printf("You won!\n");
			break;
		}
		if( trial_times == counter){
			printf("Sorry, try again\n");
			break;
		}

		counter++;
	}
	return 0;
}

void replaceStr(char word[]){
   for(int i = 0; i<strlen(word); i++){
	   if(i == strlen(word) - 1){
		   word[i] = '_';
	           printf("%c ", word[i]);
	   }
   }
   printf("\n");
}

void getStringPtr(char *word){

	char *p = word;
	while(*p != '\0'){
//		printf("%d\n",*p);
		printf("%c ", *p);
		*p++;
	}
	printf("\n");
}
