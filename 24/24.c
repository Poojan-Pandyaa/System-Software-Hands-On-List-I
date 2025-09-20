/*
============================================================================
Name : 24.c
Author : Poojan Pandya
Description : Write a program to create an orphan process.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>


int main(){
    pid_t pid;

    printf("Creating an orphan process...\n");
    printf("Original Parent PID: %d\n", getpid());

    pid = fork();

    if(pid<0){
        perror("Fork Failed");
        return 1;
    }else if(pid == 0){
        printf("Child's PID: %d\n", getpid());
        printf("Child's Parent's PID: %d\n", getppid());

        //Child sleeps while parent exits
        printf("Child is going to sleep for 10 sec\n");
        sleep(5);

        printf("Child Wokeup \n");
        printf("Child's New Parent's PID: %d\n", getppid());

        printf("Child continue working as Orphan \n");
        sleep(10);

        printf("Orphan Child exiting PID: %d\n", getpid());
        exit(0);
    }else{
        //Parent process 
        printf("Parent created child with PID: %d\n", pid);
        printf("Parent sleeping for 2 sec then exits\n");

        sleep(2);

        printf("Parent's PID: %d exiting and child will become orphan now\n", getpid());
        exit(0);
    }
    return 0;
}

/*
➜  24 gcc 24.c
➜  24 ./a.out
Creating an orphan process...
Original Parent PID: 4242
Parent created child with PID: 4243
Parent sleeping for 2 sec then exits
Child's PID: 4243
Child's Parent's PID: 4242
Child is going to sleep for 10 sec
Parent's PID: 4242 exiting and child will become orphan now
➜  24 Child Wokeup
Child's New Parent's PID: 1
Child continue working as Orphan
Orphan Child exiting PID: 4243
*/

/*
➜  ~ ps -fl
  UID   PID  PPID   C STIME   TTY           TIME CMD            F PRI NI       SZ    RSS WCHAN     S             ADDR
  501  1411  1409   0 10:42AM ttys000    0:00.58 -zsh        4006  31  0 410940512   5712 -      S+                  0
  501  4243     1   0  2:56PM ttys000    0:00.00 ./a.out        6  31  0 410602240    992 -      S                   0
  501  2840  2839   0 12:09PM ttys001    0:00.18 -zsh        4006  31  0 410809328   5232 -      S                   0
*/
//PPID = 1 for orphan