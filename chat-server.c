#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void *accept_thread_func(void *);
void *clientfunc(void *);
void broadcast_message(const char *msg, int msglen, int sender_sock);
void remove_client(void *client_ptr);

typedef struct Client Client;
struct Client {
    int sock;
    char name[16];
    pthread_t tid;
    Client *next;
};

typedef struct {
    int listsock;
} AcceptThreadData;

pthread_mutex_t clientlock = PTHREAD_MUTEX_INITIALIZER;
Client *clist = NULL;

int main() {
    int listsock;
    struct sockaddr_in myaddr;
    int opt = 1;
    pthread_t accept_tid;
    AcceptThreadData accept_data;

    printf("=== Chat Server Starting ===\n");
    fflush(stdout);

    // Create listening socket
    listsock = socket(AF_INET, SOCK_STREAM, 0);
    if (listsock < 0) {
        perror("socket");
        exit(1);
    }
    printf("Socket created: fd=%d\n", listsock);

    if (setsockopt(listsock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        close(listsock);
        exit(1);
    }

    myaddr.sin_family = AF_INET;
    myaddr.sin_port = htons(2025);  // Changed to port 2025
    myaddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listsock, (struct sockaddr *)&myaddr, sizeof(myaddr)) < 0) {
        perror("bind");
        close(listsock);
        exit(1);
    }
    printf("Bound to port 2025\n");

    if (listen(listsock, 5) < 0) {
        perror("listen");
        close(listsock);
        exit(1);
    }

    printf("\n*** Chat server ready on port 2025 ***\n");
    printf("*** Connect with: nc localhost 2025 ***\n\n");
    fflush(stdout);

    // Create accept thread
    accept_data.listsock = listsock;
    if (pthread_create(&accept_tid, NULL, accept_thread_func, &accept_data) != 0) {
        perror("pthread_create for accept thread");
        close(listsock);
        exit(1);
    }

    printf("[Main] Accept thread created, main thread monitoring...\n");
    fflush(stdout);

    // Main thread now monitors and manages the system
    while (1) {
        sleep(10);  // Periodic status check
        
        pthread_mutex_lock(&clientlock);
        int count = 0;
        Client *p;
        for (p = clist; p != NULL; p = p->next) {
            count++;
        }
        pthread_mutex_unlock(&clientlock);
        
        printf("[Main] Status: %d active clients\n", count);
        fflush(stdout);
    }

    pthread_join(accept_tid, NULL);
    close(listsock);
    return 0;
}

void *accept_thread_func(void *arg) {
    AcceptThreadData *data = (AcceptThreadData *)arg;
    int listsock = data->listsock;
    int clientsock;
    struct sockaddr_in clientaddr;
    socklen_t clientaddrlen;
    Client *newclient;

    printf("[Accept Thread] Started, listening for connections...\n");
    fflush(stdout);

    while (1) {
        printf("[Accept Thread] Waiting for connection...\n");
        fflush(stdout);

        clientaddrlen = sizeof(clientaddr);
        clientsock = accept(listsock, (struct sockaddr *)&clientaddr, &clientaddrlen);
        if (clientsock < 0) {
            perror("accept");
            continue;
        }

        printf("[Accept Thread] *** Client connected! fd=%d from %s ***\n",
               clientsock, inet_ntoa(clientaddr.sin_addr));
        fflush(stdout);

        newclient = malloc(sizeof(Client));
        if (newclient == NULL) {
            perror("malloc");
            close(clientsock);
            continue;
        }

        newclient->sock = clientsock;
        newclient->next = NULL;
        memset(newclient->name, 0, sizeof(newclient->name));

        printf("[Accept Thread] Creating client thread...\n");
        fflush(stdout);

        pthread_mutex_lock(&clientlock);
        newclient->next = clist;
        clist = newclient;
        pthread_mutex_unlock(&clientlock);

        if (pthread_create(&(newclient->tid), NULL, clientfunc, newclient) != 0) {
            perror("pthread_create");
            close(clientsock);
            remove_client(newclient);
            continue;
        }

        // Detach thread so resources are automatically freed
        pthread_detach(newclient->tid);
        printf("[Accept Thread] Client thread created and detached successfully\n");
        fflush(stdout);
    }

    return NULL;
}

void broadcast_message(const char *msg, int msglen, int sender_sock) {
    Client *p;
    int sent;

    pthread_mutex_lock(&clientlock);
    for (p = clist; p != NULL; p = p->next) {
        printf("[Broadcast] Sending to fd=%d\n", p->sock);
        fflush(stdout);
        
        sent = send(p->sock, msg, msglen, MSG_NOSIGNAL);
        if (sent < 0) {
            printf("[Broadcast] Failed to send to fd=%d\n", p->sock);
            fflush(stdout);
        }
    }
    pthread_mutex_unlock(&clientlock);
}

void remove_client(void *client_ptr) {
    Client *me = (Client *)client_ptr;
    Client *p;

    pthread_mutex_lock(&clientlock);
    if (me == clist) {
        clist = me->next;
    } else {
        for (p = clist; p != NULL && p->next != me; p = p->next)
            ;
        if (p != NULL)
            p->next = me->next;
    }
    pthread_mutex_unlock(&clientlock);
}

void *clientfunc(void *a) {
    Client *me;
    char buf[1024];
    char msgbuf[1064];  // Extra space for username prompt
    int n, promptlen;

    me = (Client *)a;
    printf("[Client Thread] Started for fd=%d\n", me->sock);
    fflush(stdout);

    // Send welcome message
    const char *welcome = "Enter your username: ";
    send(me->sock, welcome, strlen(welcome), MSG_NOSIGNAL);

    // Receive username
    printf("[Client Thread] Waiting for username...\n");
    fflush(stdout);
    
    n = recv(me->sock, buf, sizeof(buf) - 1, 0);
    printf("[Client Thread] recv returned %d\n", n);
    fflush(stdout);

    if (n <= 0) {
        printf("[Client Thread] Client disconnected before sending username (n=%d)\n", n);
        fflush(stdout);
        close(me->sock);
        remove_client(me);
        free(me);
        pthread_exit(NULL);
    }

    // Null-terminate and clean up username
    buf[n] = '\0';
    
    // Remove trailing newline/carriage return
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r')) {
        buf[--n] = '\0';
    }

    // Limit username length
    if (n > 15) {
        buf[15] = '\0';
        n = 15;
    }

    if (n == 0) {
        strcpy(me->name, "Anonymous");
    } else {
        strcpy(me->name, buf);
    }

    printf("[Client Thread] User '%s' joined (fd=%d)\n", me->name, me->sock);
    fflush(stdout);

    // Prepare prompt: "username> "
    promptlen = snprintf(msgbuf, sizeof(msgbuf), "%s> ", me->name);
    if (promptlen < 0 || promptlen >= sizeof(msgbuf)) {
        printf("[Client Thread] Error formatting prompt\n");
        close(me->sock);
        remove_client(me);
        free(me);
        pthread_exit(NULL);
    }

    // Announce user joined to all clients
    char joinmsg[256];
    int joinlen = snprintf(joinmsg, sizeof(joinmsg), "*** %s joined the chat ***\n", me->name);
    if (joinlen > 0 && joinlen < sizeof(joinmsg)) {
        broadcast_message(joinmsg, joinlen, me->sock);
    }

    // Main message loop
    while (1) {
        printf("[Client Thread] Waiting for message from '%s'...\n", me->name);
        fflush(stdout);

        // Receive message (leave room for prompt prefix)
        n = recv(me->sock, msgbuf + promptlen, sizeof(msgbuf) - promptlen - 1, 0);
        printf("[Client Thread] Received %d bytes from '%s'\n", n, me->name);
        fflush(stdout);

        if (n <= 0) {
            printf("[Client Thread] User '%s' disconnected\n", me->name);
            fflush(stdout);

            // Announce user left
            char leavemsg[256];
            int leavelen = snprintf(leavemsg, sizeof(leavemsg), 
                                   "*** %s left the chat ***\n", me->name);
            if (leavelen > 0 && leavelen < sizeof(leavemsg)) {
                broadcast_message(leavemsg, leavelen, me->sock);
            }

            close(me->sock);
            remove_client(me);
            free(me);
            pthread_exit(NULL);
        }

        // Null-terminate the message
        msgbuf[promptlen + n] = '\0';

        printf("[Client Thread] Broadcasting: %.*s", n, msgbuf + promptlen);
        fflush(stdout);

        // Broadcast to all clients
        broadcast_message(msgbuf, n + promptlen, me->sock);
    }

    return NULL;
}
