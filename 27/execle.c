/*
============================================================================
Name : 27.c
Author : Poojan Pandya
Description : Write a program to execute ls -Rl by the following system calls
                b. execlp
Date: 7th Sept, 2025.
============================================================================
*/
#include <unistd.h>
#include <stdio.h>

int main() {
    // Environment variables array
    char *envp[] = {"PATH=/bin", "HOME=/home/user", NULL};

    // Execute "ls -Rl" using execle system call
    execle("/bin/ls", "ls", "-Rl", (char *)NULL, envp);
    // If execle fails
    perror("execle failed");
    return 1;
}
/*
➜  27 gcc -o execle execle.c
➜  27 ./execle
total 400
-rwxr-xr-x@ 1 poojanpandya  staff  33464 Sep  6 19:04 execl
-rw-r--r--  1 poojanpandya  staff    216 Sep  6 19:04 execl.c
-rwxr-xr-x@ 1 poojanpandya  staff  33608 Sep  6 20:24 execle
-rw-r--r--  1 poojanpandya  staff    359 Sep  6 20:26 execle.c
-rwxr-xr-x@ 1 poojanpandya  staff  33480 Sep  6 20:24 execlp
-rw-r--r--  1 poojanpandya  staff    894 Sep  6 20:25 execlp.c
-rwxr-xr-x@ 1 poojanpandya  staff  33592 Sep  6 20:24 execv
-rw-r--r--  1 poojanpandya  staff    235 Sep  6 19:06 execv.c
-rwxr-xr-x@ 1 poojanpandya  staff  33608 Sep  6 20:25 execvp
-rw-r--r--  1 poojanpandya  staff    234 Sep  6 19:06 execvp.c
*/
