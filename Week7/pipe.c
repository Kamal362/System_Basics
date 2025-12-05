#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int 
main() {
	int pid;
	int pfd[2]; //process file descripters 
        
	pipe(pfd);
	pid = fork();
	if(pid == 0) {
	       close(pfd[0]);
               sleep(1);
               write(pfd[1]), "Hello There\n", 12);
               sleep(1);
               write(pfd[1]), "Byeeeee\n", 8);
	}
        else {
	close(pfd[1]);
        while(1) {

             	}
	}
}	
