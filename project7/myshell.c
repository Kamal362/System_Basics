#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64
#define MAX_PIPES 16

// Structure to hold a single command with its redirections
typedef struct {
    char* args[MAX_ARGS];
    char* inputFile;
    char* outputFile;
    int appendMode;  // 0 for >, 1 for >>
} Command;

// Parse a single command (handles redirections)
void parseCommand(char* input, Command* cmd) {
    int i = 0;
    cmd->inputFile = NULL;
    cmd->outputFile = NULL;
    cmd->appendMode = 0;
    
    char* token = strtok(input, " \t\n");
    
    while (token != NULL && i < MAX_ARGS - 1) {
        if (strcmp(token, "<") == 0) {
            // Input redirection
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                cmd->inputFile = token;
            }
        } else if (strcmp(token, ">") == 0) {
            // Output redirection (truncate)
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                cmd->outputFile = token;
                cmd->appendMode = 0;
            }
        } else if (strcmp(token, ">>") == 0) {
            // Output redirection (append)
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                cmd->outputFile = token;
                cmd->appendMode = 1;
            }
        } else {
            cmd->args[i++] = token;
        }
        token = strtok(NULL, " \t\n");
    }
    cmd->args[i] = NULL;
}

// Split input by pipes
int splitPipes(char* input, char* commands[]) {
    int count = 0;
    char* token = strtok(input, "|");
    
    while (token != NULL && count < MAX_PIPES) {
        commands[count++] = token;
        token = strtok(NULL, "|");
    }
    return count;
}

// Execute a single command with redirections
void executeSimpleCommand(Command* cmd) {
    // Handle input redirection
    if (cmd->inputFile != NULL) {
        int fd = open(cmd->inputFile, O_RDONLY);
        if (fd < 0) {
            perror(cmd->inputFile);
            exit(1);
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }
    
    // Handle output redirection
    if (cmd->outputFile != NULL) {
        int flags = O_WRONLY | O_CREAT;
        flags |= cmd->appendMode ? O_APPEND : O_TRUNC;
        
        int fd = open(cmd->outputFile, flags, 0644);
        if (fd < 0) {
            perror(cmd->outputFile);
            exit(1);
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
    
    // Execute command
    if (execvp(cmd->args[0], cmd->args) < 0) {
        perror(cmd->args[0]);
        exit(1);
    }
}

// Execute pipeline of commands
void executePipeline(Command* commands, int numCommands) {
    int pipes[MAX_PIPES][2];
    pid_t pids[MAX_PIPES];
    
    // Create all pipes
    for (int i = 0; i < numCommands - 1; i++) {
        if (pipe(pipes[i]) < 0) {
            perror("pipe");
            return;
        }
    }
    
    // Fork and execute each command
    for (int i = 0; i < numCommands; i++) {
        pids[i] = fork();
        
        if (pids[i] < 0) {
            perror("fork");
            return;
        }
        
        if (pids[i] == 0) {
            // Child process
            
            // Redirect input from previous pipe
            if (i > 0) {
                dup2(pipes[i-1][0], STDIN_FILENO);
            }
            
            // Redirect output to next pipe
            if (i < numCommands - 1) {
                dup2(pipes[i][1], STDOUT_FILENO);
            }
            
            // Close all pipe file descriptors
            for (int j = 0; j < numCommands - 1; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }
            
            // Execute the command
            executeSimpleCommand(&commands[i]);
        }
    }
    
    // Parent: close all pipes
    for (int i = 0; i < numCommands - 1; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
    
    // Wait for all children
    for (int i = 0; i < numCommands; i++) {
        waitpid(pids[i], NULL, 0);
    }
}

int main() {
    char input[MAX_INPUT];
    char inputCopy[MAX_INPUT];
    char* pipeCommands[MAX_PIPES];
    Command commands[MAX_PIPES];
    
    printf("Welcome to myshell part-2!\n");
    printf("Type 'exit' to quit.\n");
    
    while (1) {
        // Print prompt
        printf("myshell> ");
        fflush(stdout);
        
        // Read input
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            break;
        }
        
        // Make a copy for parsing
        strcpy(inputCopy, input);
        
        // Split by pipes
        int numPipes = splitPipes(inputCopy, pipeCommands);
        
        if (numPipes == 0) {
            continue;  // Empty input
        }
        
        // Parse each command
        for (int i = 0; i < numPipes; i++) {
            parseCommand(pipeCommands[i], &commands[i]);
        }
        
        // Check if empty command
        if (commands[0].args[0] == NULL) {
            continue;
        }
        
        // Built-in: exit
        if (strcmp(commands[0].args[0], "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }
        
        // Built-in: cd
        if (strcmp(commands[0].args[0], "cd") == 0) {
            if (commands[0].args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else {
                if (chdir(commands[0].args[1]) != 0) {
                    perror("cd");
                }
            }
            continue;
        }
        
        // Execute command(s)
        if (numPipes == 1) {
            // Single command - fork and execute
            pid_t pid = fork();
            if (pid < 0) {
                perror("fork");
            } else if (pid == 0) {
                executeSimpleCommand(&commands[0]);
            } else {
                waitpid(pid, NULL, 0);
            }
        } else {
            // Pipeline - execute all commands
            executePipeline(commands, numPipes);
        }
    }
    
    return 0;
}
