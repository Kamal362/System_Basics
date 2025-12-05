#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

void dochild(int, int);
void doparent(int, int);

int main (int argc, char argv[]){
	int who;
	int infd, outfd; // fd means file descripter
	int child;

	who = atoi(argv[1]);
	if(who == 0) {
		outfd = open("chart1", O_RDONLY);
		infd = open("chart0", O_WRONLY);

	}
	else {
	        infd = open("chart0", O_RDONLY);
		outfd = open("chart1", O_WRONLY);
	}
	printf("infd =  %d outdf = %d\n", infd, outfd);

	child = fork();
	if(child == 0){
		dochild(infd, outfd);
	}
	else{
		doparent(infd, outfd);
	}


}
void runprog(char *cmd){
	int pid;
	char *nl;
 	nl = strchr(cmd, '\n');
        *nl = '\0';
        pid = fork();
        
        if(pid == 0) {
		if(fd != -1){
			close(1);
			dup(fd);
		}
	    execlp(cmd,cmd, NULL);
            perror(cmd);
            exit(1);
          }
          else{
	    wait(NULL);
	  }
}	
void dochild(int in, int out){

   char buf[128];
   int n;
   close (out);
   while(1){
     n = read(in, buf, 128);
     if(n <= 0)
        return;
      write (1, buf, n);
   }
}

void doparent(int in, int out){
	char buf[128];
	int n;

	close(in);
	while(1) {
		n = read(0, buf, 128);
		if(n <= 0)
			return;
		if(buf[0] == '!')
			runprog(buf+1, -1);
		else if (buf[0] == '>') 
		      	........
		else 
		       write(out, buf, n);
	}
}
