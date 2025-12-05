#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

// Parse input into arguments, handle output redirection
int parseInput(char* input, char** args, char** outputFile) {
    int i = 0;
    *outputFile = NULL;
    
    char* token = strtok(input, " \t\n");
    
    while (token != NULL && i < MAX_ARGS - 1) {
        if (strcmp(token, ">") == 0) {
            // Next token is the output file
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                *outputFile = token;
            }
            break;  // Stop parsing after redirection
        }
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
    return i;
}

// Execute command with optional output redirection
void executeCommand(char** args, char* outputFile) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("fork");
        return;
    }
    
    if (pid == 0) {
        // Child process
        
        // Handle output redirection
        if (outputFile != NULL) {
            int fd = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                perror("open");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);  // Redirect stdout to file
            close(fd);
        }
        
        // Execute command
        if (execvp(args[0], args) < 0) {
            perror(args[0]);
            exit(1);
        }
    } else {
        // Parent process - wait for child
        int status;
        waitpid(pid, &status, 0);
    }
}

int main() {
    char input[MAX_INPUT];
    char* args[MAX_ARGS];
    char* outputFile;
    
    printf("Welcome to myshell!\n");
    printf("Type 'exit' to quit.\n");
    
    while (1) {
        // Print prompt
        printf("myshell> ");
        fflush(stdout);
        
        // Read input
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            break;
        }
        
        // Parse input
        int argCount = parseInput(input, args, &outputFile);
        
        if (argCount == 0) {
            continue;  // Empty input
        }
        
        // Built-in: exit
        if (strcmp(args[0], "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }
        
        // Built-in: cd
        if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else {
                if (chdir(args[1]) != 0) {
                    perror("cd");
                }
            }
            continue;
        }
        
        // Execute external command
        executeCommand(args, outputFile);
    }
    
    return 0;
}
