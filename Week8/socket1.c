#include <stdion.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>


int main(int argc, char* argv[]){
	int sock;
	char buf[1024];
	struct sockaddr_in remote;

	sock = socket(AF_INET, SOCK_STREAM, 0);

	remote.sin_family = AF_INET;
	remote.sin_port = htons(atoi(argv[2]));

	if(connect(sock, (struct sockaddr *)&remote, sizeof(struct sockaddr_in)) < 0){
	       perror("Connect");
               exit(1);
	}

	n = recv(sock, buf, 1024, 0);
	buf[n] = '\0';
	printf("%d", buf);
}
