#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "cc.h"

void print_menu() {
    printf("\n");
    printf("========================================\n");
    printf("  Classic Computer Database Menu\n");
    printf("========================================\n");
    printf("1. Add Computer (ccadd)\n");
    printf("2. List All Computers (cclist)\n");
    printf("3. View Computer by ID (ccitem)\n");
    printf("4. Edit Computer (ccedit)\n");
    printf("5. Delete Computer (ccdel)\n");
    printf("6. Search Computers (ccmatch)\n");
    printf("7. Search by Year Range (ccyear)\n");
    printf("8. Database Statistics (ccstat)\n");
    printf("9. Quit\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void run_ccadd() {
    char name[NAMELEN], make[MAKELEN], cpu[CPULEN], memory[MEMLEN], desc[DESCLEN];
    char year_str[10];
    int choice;
    
    printf("\n--- Add Computer ---\n");
    printf("1. Auto-assign ID\n");
    printf("2. Specify ID\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    clear_input_buffer();
    
    printf("Enter Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    
    printf("Enter Make: ");
    fgets(make, sizeof(make), stdin);
    make[strcspn(make, "\n")] = '\0';
    
    printf("Enter CPU: ");
    fgets(cpu, sizeof(cpu), stdin);
    cpu[strcspn(cpu, "\n")] = '\0';
    
    printf("Enter Memory: ");
    fgets(memory, sizeof(memory), stdin);
    memory[strcspn(memory, "\n")] = '\0';
    
    printf("Enter Year: ");
    fgets(year_str, sizeof(year_str), stdin);
    year_str[strcspn(year_str, "\n")] = '\0';
    
    printf("Enter Description: ");
    fgets(desc, sizeof(desc), stdin);
    desc[strcspn(desc, "\n")] = '\0';
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        if (choice == 1) {
            execl("./ccadd", "ccadd", "-a", name, make, cpu, memory, year_str, desc, NULL);
        } else {
            char id_str[10];
            printf("Enter ID: ");
            fgets(id_str, sizeof(id_str), stdin);
            id_str[strcspn(id_str, "\n")] = '\0';
            execl("./ccadd", "ccadd", id_str, name, make, cpu, memory, year_str, desc, NULL);
        }
        perror("execl ccadd");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            printf("\nProcess completed with exit code: %d\n", WEXITSTATUS(status));
        }
    }
}

void run_cclist() {
    printf("\n--- List All Computers ---\n");
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        execl("./cclist", "cclist", NULL);
        perror("execl cclist");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void run_ccitem() {
    char id_str[10];
    
    printf("\n--- View Computer by ID ---\n");
    printf("Enter Computer ID: ");
    fgets(id_str, sizeof(id_str), stdin);
    id_str[strcspn(id_str, "\n")] = '\0';
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        execl("./ccitem", "ccitem", id_str, NULL);
        perror("execl ccitem");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void run_ccedit() {
    char id_str[10];
    
    printf("\n--- Edit Computer ---\n");
    printf("Enter Computer ID to edit: ");
    fgets(id_str, sizeof(id_str), stdin);
    id_str[strcspn(id_str, "\n")] = '\0';
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        execl("./ccedit", "ccedit", id_str, NULL);
        perror("execl ccedit");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void run_ccdel() {
    char id_str[10];
    
    printf("\n--- Delete Computer ---\n");
    printf("Enter Computer ID to delete: ");
    fgets(id_str, sizeof(id_str), stdin);
    id_str[strcspn(id_str, "\n")] = '\0';
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        execl("./ccdel", "ccdel", id_str, NULL);
        perror("execl ccdel");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void run_ccmatch() {
    char search_term[256];
    
    printf("\n--- Search Computers ---\n");
    printf("Enter search term: ");
    fgets(search_term, sizeof(search_term), stdin);
    search_term[strcspn(search_term, "\n")] = '\0';
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        execl("./ccmatch", "ccmatch", search_term, NULL);
        perror("execl ccmatch");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void run_ccyear() {
    char year_start[10], year_end[10];
    
    printf("\n--- Search by Year Range ---\n");
    printf("Enter start year: ");
    fgets(year_start, sizeof(year_start), stdin);
    year_start[strcspn(year_start, "\n")] = '\0';
    
    printf("Enter end year: ");
    fgets(year_end, sizeof(year_end), stdin);
    year_end[strcspn(year_end, "\n")] = '\0';
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        execl("./ccyear", "ccyear", year_start, year_end, NULL);
        perror("execl ccyear");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void run_ccstat() {
    printf("\n--- Database Statistics ---\n");
    
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork");
        return;
    } else if (pid == 0) {
        // Child process
        execl("./ccstat", "ccstat", NULL);
        perror("execl ccstat");
        exit(1);
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

int main() {
    int choice;
    
    printf("Welcome to Classic Computer Database System\n");
    
    while (1) {
        print_menu();
        
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        clear_input_buffer();
        
        switch (choice) {
            case 1:
                run_ccadd();
                break;
            case 2:
                run_cclist();
                break;
            case 3:
                run_ccitem();
                break;
            case 4:
                run_ccedit();
                break;
            case 5:
                run_ccdel();
                break;
            case 6:
                run_ccmatch();
                break;
            case 7:
                run_ccyear();
                break;
            case 8:
                run_ccstat();
                break;
            case 9:
                printf("\nExiting Classic Computer Database System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please select 1-9.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
    
    return 0;
}
