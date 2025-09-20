/*
============================================================================
Name : 21.c
Author : Poojan Pandya
Description : Write a program, call fork and print the parent and child process id.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid = fork();  // Create a new process

    if (pid < 0) {
        // Error occurred during fork
        perror("fork failed");
        return 1;
    }
    else if (pid == 0) {
        // This is the child process
        printf("Child process: PID = %d, Parent PID = %d\n", getpid(), getppid());
    }
    else {
        // This is the parent process
        printf("Parent process: PID = %d, Child PID = %d\n", getpid(), pid);
    }

    return 0;
}

/*
➜  21 gcc 21.c
➜  21 ./a.out
Parent process: PID = 3062, Child PID = 3063
Child process: PID = 3063, Parent PID = 3062
*/
