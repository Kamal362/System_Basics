#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

// Parse input into arguments
int parseInput(char* input, char** args) {
    int i = 0;
    char* token = strtok(input, " \t\n");
    
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;  // NULL-terminate the array
    return i;
}

// Execute a command
void executeCommand(char** args) {
    pid_t pid = fork();
    
    if (pid < 0) {
        // Fork failed
        perror("Fork failed");
        return;
    }
    
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            printf("Command not found: %s\n", args[0]);
            exit(1);
        }
    } else {
        // Parent process - wait for child
        int status;
        waitpid(pid, &status, 0);
    }
}

// Built-in commands
int handleBuiltins(char** args) {
    if (args[0] == NULL) {
        return 1;  // Empty command
    }
    
    // Exit command
    if (strcmp(args[0], "exit") == 0) {
        printf("Goodbye!\n");
        exit(0);
    }
    
    // Change directory
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd");
            }
        }
        return 1;
    }
    
    return 0;  // Not a builtin
}

int main() {
    char input[MAX_INPUT];
    char* args[MAX_ARGS];
    
    printf("Simple Terminal - Type 'exit' to quit\n");
    
    while (1) {
        // Print prompt
        printf("myshell> ");
        fflush(stdout);
        
        // Read input
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            break;
        }
        
        // Parse input
        int argCount = parseInput(input, args);
        
        if (argCount == 0) {
            continue;  // Empty input
        }
        
        // Check for built-in commands
        if (handleBuiltins(args)) {
            continue;
        }
        
        // Execute external command
        executeCommand(args);
    }
    
    return 0;
}
