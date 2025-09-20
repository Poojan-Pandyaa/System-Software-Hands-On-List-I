/*
============================================================================
Name : 25.c
Author : Poojan Pandya
Description : Write a program to create three child processes. The parent should wait for a particular child (use
waitpid system call).
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    pid_t child1, child2, child3;
    int status;
    pid_t waited_pid;
    
    printf("=== Creating Three Child Processes ===\n");
    printf("Parent PID: %d\n", getpid());
    
    // Create first child
    child1 = fork();
    if (child1 == 0) {
        // First child process
        printf("Child 1: PID = %d, Parent = %d\n", getpid(), getppid());
        printf("Child 1: Working for 3 seconds...\n");
        sleep(3);
        printf("Child 1: Exiting with status 10\n");
        exit(10);
    }
    
    // Create second child
    child2 = fork();
    if (child2 == 0) {
        // Second child process
        printf("Child 2: PID = %d, Parent = %d\n", getpid(), getppid());
        printf("Child 2: Working for 5 seconds...\n");
        sleep(5);
        printf("Child 2: Exiting with status 20\n");
        exit(20);
    }
    
    // Create third child
    child3 = fork();
    if (child3 == 0) {
        // Third child process
        printf("Child 3: PID = %d, Parent = %d\n", getpid(), getppid());
        printf("Child 3: Working for 2 seconds...\n");
        sleep(2);
        printf("Child 3: Exiting with status 30\n");
        exit(30);
    }
    
    // Parent process
    printf("\nParent created three children:\n");
    printf("Child 1 PID: %d\n", child1);
    printf("Child 2 PID: %d\n", child2);
    printf("Child 3 PID: %d\n", child3);
    
    // Wait for specific child (Child 2 in this case)
    printf("\nParent waiting specifically for Child 2 (PID: %d)...\n", child2);
    
    waited_pid = waitpid(child2, &status, 0);
    
    if (waited_pid == child2) {
        printf("Successfully waited for Child 2!\n");
        if (WIFEXITED(status)) {
            printf("Child 2 exited with status: %d\n", WEXITSTATUS(status));
        }
    } else {
        printf("Error waiting for Child 2\n");
    }
    
    return 0;
}

/*
➜  25 gcc 25.c
➜  25 ./a.out
=== Creating Three Child Processes ===
Parent PID: 4716
Child 1: PID = 4717, Parent = 4716
Child 1: Working for 3 seconds...
Child 2: PID = 4718, Parent = 4716

Child 2: Working for 5 seconds...
Parent created three children:
Child 1 PID: 4717
Child 2 PID: 4718
Child 3 PID: 4719

Parent waiting specifically for Child 2 (PID: 4718)...
Child 3: PID = 4719, Parent = 4716
Child 3: Working for 2 seconds...
Child 3: Exiting with status 30
Child 1: Exiting with status 10
Child 2: Exiting with status 20
Successfully waited for Child 2!
Child 2 exited with status: 20

*/