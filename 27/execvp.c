/*
============================================================================
Name : 27.c
Author : Poojan Pandya
Description : Write a program to execute ls -Rl by the following system calls
                e. execvp
Date: 7th Sept, 2025.
============================================================================
*/
#include <unistd.h>
#include <stdio.h>

int main() {
    char *args[] = {"ls", "-Rl", NULL};
    // Execute "ls -Rl" using execvp system call
    execvp("ls", args);
    // If execvp fails
    perror("execvp failed");
    return 1;
}
/*
➜  27 gcc -o execvp execvp.c
➜  27 ./execvp
total 400
-rwxr-xr-x@ 1 poojanpandya  staff  33464  6 Sep 19:04 execl
-rw-r--r--  1 poojanpandya  staff    216  6 Sep 19:04 execl.c
-rwxr-xr-x@ 1 poojanpandya  staff  33608  6 Sep 20:24 execle
-rw-r--r--  1 poojanpandya  staff    321  6 Sep 19:06 execle.c
-rwxr-xr-x@ 1 poojanpandya  staff  33480  6 Sep 20:24 execlp
-rw-r--r--  1 poojanpandya  staff    215  6 Sep 19:05 execlp.c
-rwxr-xr-x@ 1 poojanpandya  staff  33592  6 Sep 20:24 execv
-rw-r--r--  1 poojanpandya  staff    235  6 Sep 19:06 execv.c
-rwxr-xr-x@ 1 poojanpandya  staff  33608  6 Sep 20:25 execvp
-rw-r--r--  1 poojanpandya  staff    234  6 Sep 19:06 execvp.c
*/
