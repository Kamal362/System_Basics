#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int 
main(){
  
	// how the fork program works, it creates two copies of program (parents and child)
	int pid; // that's the process id
        
        pid = fork();

	// for child instance 
	if (pid == 0){
		printf("i am the child, my PID is %d\n", getpid());
	}
	else{
		printf("i am the parent, my PID is %d and my new child's PID is %d\n", getpidi(), pid);
	}
	
	return 0;


}
