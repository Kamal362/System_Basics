#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <unistd.h>

void *clientfunc(void *);

typedef struct Client Client;
struct Client
{
    int sock;
    char name[16];
    pthread_t tid;
    Client *next;
};

pthread_mutex_t clientlock;
Client *clist;

int main()
{
    int listsock;
    int clientsock;
    struct sockaddr_in myaddr, clientaddr;
    socklen_t clientaddrlen;
    Client *newclient;
    int opt = 1;

    // Initialize mutex
    pthread_mutex_init(&clientlock, NULL);

    listsock = socket(AF_INET, SOCK_STREAM, 0);
    if (listsock < 0)
    {
        perror("socket");
        exit(1);
    }

    // Allow port reuse
    if (setsockopt(listsock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("setsockopt");
        exit(1);
    }

    myaddr.sin_family = AF_INET;
    myaddr.sin_port = htons(2024);
    myaddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listsock, (struct sockaddr *)&myaddr, sizeof(struct sockaddr_in)) < 0)
    {
        perror("bind");
        exit(1);
    }

    if (listen(listsock, 5) < 0)
    {
        perror("listen");
        exit(1);
    }

    printf("Chat server started on port 2024\n");
    printf("Waiting for connections...\n");

    while (1)
    {
        clientaddrlen = sizeof(struct sockaddr_in);
        clientsock = accept(listsock, (struct sockaddr *)&clientaddr, &clientaddrlen);

        if (clientsock < 0)
        {
            perror("accept");
            continue;
        }

        printf("New client connected from %s\n", inet_ntoa(clientaddr.sin_addr));

        newclient = malloc(sizeof(Client));
        newclient->sock = clientsock;

        pthread_mutex_lock(&clientlock);
        newclient->next = clist;
        clist = newclient;
        pthread_mutex_unlock(&clientlock);

        pthread_create(&(newclient->tid), NULL, clientfunc, newclient);
    }
}

void *clientfunc(void *a)
{
    Client *me, *p;
    char buf[1024];
    int n, snlen;

    me = a;

    // Receive username
    n = recv(me->sock, buf, 1024, 0);
    if (n <= 0)
    {
        close(me->sock);
        pthread_exit(NULL);
    }

    if (buf[n - 1] == '\n')
        n--;
    if (n > 15)
        n = 15;
    buf[n] = '\0';
    strcpy(me->name, buf);

    printf("User '%s' joined the chat\n", me->name);

    buf[n++] = '>';
    buf[n++] = ' ';
    snlen = n;

    while (1)
    {
        n = recv(me->sock, buf + snlen, 1024 - snlen, 0);
        if (n <= 0)
        {
            printf("User '%s' disconnected\n", me->name);

            pthread_mutex_lock(&clientlock);
            if (me == clist)
            {
                clist = me->next;
            }
            else
            {
                for (p = clist; p->next != me; p = p->next)
                    ;
                p->next = me->next;
            }
            pthread_mutex_unlock(&clientlock);

            close(me->sock);
            free(me);
            pthread_exit(NULL);
        }

        pthread_mutex_lock(&clientlock);
        for (p = clist; p != NULL; p = p->next)
        {
            send(p->sock, buf, n + snlen, 0);
        }
        pthread_mutex_unlock(&clientlock);
    }
}