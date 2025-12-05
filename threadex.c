#include <stdio.h>
#include <pthread.h>
#include <unistd.h>


void *child_thread(void *);
int counter;

pthread_mutex_t countlock = PTHREAD_MUTEX_INITIALIZER;

int main(){
	pthread_t child;
        
	//when getting different results when run, you need to apply locks
	pthread_create(&child, NULL, child_thread, NULL);
	printf("Child Created.\n");:wq

	for(int i=0; i<=10000; i++){
		pthread_mutex_lock(&countlock);
		counter++;
		pthread_mutex_unlock(&countlock);
	}
	printf("Waiting for Child\n");
	pthread_join(child, NULL);
	printf("Child joined with %d; exiting\n", x);
}

void *child_thread(void *x){
	printf("In child\n");
	//sleep(1);
	for(int i=0; i<10000; i++){
		pthread_mutex_lock(&countlock);
		counter++;
		pthread_mutex_unlock(&countlock);
	}
	printf("child Exiting\n");
	return NULL;
}

