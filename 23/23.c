/*
============================================================================
Name : 23.c
Author : Poojan Pandya
Description : Write a program to create a Zombie state of the running program.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    pid_t pid;
    
    printf("Creating a zombie process...\n");
    printf("Parent PID: %d\n", getpid());
    
    pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("Child process (PID: %d) is running\n", getpid());
        printf("Child process exiting...\n");
        exit(0);
    }
    else {
        // Parent process
        printf("Parent created child with PID: %d\n", pid);
        printf("Parent sleeping for 30 seconds (child becomes zombie)\n");
        
        sleep(30);
        
        printf("Parent waking up after 30 seconds\n");        
        
        sleep(10);
        
        printf("Parent exiting (zombie will be cleaned up by init)\n");
    }
    
    return 0;
}

/*
➜  23 ./a.out
Creating a zombie process...
Parent PID: 3877
Parent created child with PID: 3878
Parent sleeping for 30 seconds (child becomes zombie)
Child process (PID: 3878) is running
Child process exiting...

Parent waking up after 30 seconds
Parent exiting (zombie will be cleaned up by init)
*/

/*
~ ps -fl
  UID   PID  PPID   C STIME   TTY           TIME CMD              F PRI NI       SZ    RSS WCHAN     S             ADDR
  501  1411  1409   0 10:42AM ttys000    0:00.52 -zsh          4006  31  0 410940512   5616 -      S                   0
  501  3877  1411   0  2:20PM ttys000    0:00.00 ./a.out       4006  31  0 410601216   1200 -      S+                  0
  501  3878  3877   0  2:20PM ttys000    0:00.00 <defunct>     2006   0  0        0      0 -      Z+                  0
  501  2840  2839   0 12:09PM ttys001    0:00.14 -zsh          4006  31  0 410809328   4096 -      S                   0
*/

//I’ll help you create a C program that demonstrates how to create a zombie process.
//A zombie process occurs when a child process has finished execution but its parent
//process hasn’t read its exit status using `wait()` or `waitpid()`.