/*
============================================================================
Name : 26a.c
Author : Poojan Pandya
Description : Write a program to execute an executable program.
                a. use some executable program
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/types.h>

int main() {
    pid_t pid;
    int status;
    
    printf("Parent PID: %d\n", getpid());
    
    pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }else if (pid == 0) {
        // Child process - execute the target program
        printf("About to execute './a'\n");
        printf("Child's PID: %d\n", getpid());
        
        // Execute the target program
        execl("./a", "a", NULL);
        
        // This line will only execute if execl() fails
        perror("execl failed");
        exit(1);
    }else{
        // Parent process - wait for child to complete
        printf("Parent waiting for child to complete execution...\n");
        
        wait(&status);
        
        if (WIFEXITED(status)) {
            printf("Parent: Child exited with status %d\n", WEXITSTATUS(status));
        }
        
        printf("Parent: Execution completed\n");
    }
    
    return 0;
}

/*
➜  26 gcc -o exec_program exec_program.c
➜  26 gcc -o a a.c
➜  26 ./exec_program
Parent PID: 6351
Parent waiting for child to complete execution...
About to execute './a'
Child's PID: 6352
Hello! I am the target executable program.
My PID is: 6352
Target program is running successfully!
Parent: Child exited with status 69
Parent: Execution completed
*/