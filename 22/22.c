/*
============================================================================
Name : 22.c
Author : Poojan Pandya
Description : Write a program, open a file, call fork, and then write to the file by both the child as well as the
parent processes. Check output of the file.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int fd;
    pid_t pid;

    // Open file (create if it doesn't exist, write-only, append)
    fd = open("result.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        perror("Failed to open file");
        return 1;
    }

    // Fork a child process
    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        close(fd);
        return 1;
    }
    else if (pid == 0) {
        // Child process writes to file
        char child_text[] = "Child writing to file\n";
        write(fd, child_text, strlen(child_text));
        printf("Child process wrote to file.\n");
    }
    else {
        // Parent process writes to file
        char parent_text[] = "Parent writing to file\n";
        write(fd, parent_text, strlen(parent_text));
        printf("Parent process wrote to file.\n");
    }

    close(fd);
    return 0;
}


/*
➜  22 gcc 22.c
➜  22 ./a.out
Parent process wrote to file.
Child process wrote to file.
*/
