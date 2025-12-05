#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

void doparent(int);
void runcrypt(char *, int, int, int);

int main(int argc, char *argv[])
{
    int myinst;
    int infd, outfd, cryptpipe[2];
    char *key1, *key2;

    myinst = atoi(argv[1]);
    if (myinst == 0)
    {
        infd = open("chat0", O_RDONLY);
        outfd = open("chat1", O_WRONLY);
        key1 = "first chat key";
        key2 = "second chat key";
    }
    else
    {
        outfd = open("chat0", O_WRONLY);
        infd = open("chat1", O_RDONLY);
        key1 = "second chat key";
        key2 = "first chat key";
    }
    runcrypt(key1, infd, 1, -1);
    pipe(cryptpipe);
    runcrypt(key2, cryptpipe[0], outfd, cryptpipe[1]);
    doparent(cryptpipe[1]);
}

void doparent(int wr)
{
    char buf[256];
    char *tokens[64];
    int n, i;

    while (1)
    {
        n = read(0, buf, 256);
        if (n <= 0)
            break;
        if (buf[0] == '>')
        {
            if (fork() == 0)
            {
                close(1);
                dup(wr);
                close(wr);
                buf[n - 1] = '\0';
                tokens[0] = strtok(buf + 1, " \t\n");
                for (i = 1; i < 63; i++)
                {
                    tokens[i] = strtok(NULL, " \t\n");
                    if (tokens[i] == NULL)
                        break;
                }
                tokens[63] = NULL;
                execvp(tokens[0], tokens);
                perror("exec");
                exit(1);
            }
            else
            {
                wait(NULL);
            }
        }
        else
        {
            write(wr, buf, n);
        }
    }
}

void runcrypt(char *key, int infd, int outfd, int clfd)
{
    if (fork() == 0)
    {
        if (infd != 0)
        {
            close(0);
            dup(infd);
            close(infd);
        }
        if (outfd != 1)
        {
            close(1);
            dup(outfd);
            close(outfd);
        }
        if (clfd != -1)
        {
            close(clfd);
        }
        execl("crypt", "crypt", key, NULL);
        fprintf(stderr, "Couldn't start crypto\n");
        exit(1);
    }
}
