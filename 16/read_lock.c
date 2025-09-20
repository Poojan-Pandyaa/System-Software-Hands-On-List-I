/*
============================================================================
Name : 16.c
Author : Poojan Pandya
Description : Write a program to perform mandatory locking.
a. Implement write lock
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

void read_lock(int fd) {
    struct flock lock;
    lock.l_type = F_RDLCK;       // Read lock
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;            // Beginning of the file
    lock.l_len = 0;              // Lock the whole file

    if (fcntl(fd, F_SETLKW, &lock) == -1) { // Blocking lock
        perror("Read Lock failed");
        exit(1);
    }
    printf("Read lock acquired\n");
}

void unlock(int fd) {
    struct flock lock;
    lock.l_type = F_UNLCK;       // Unlock
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;

    if (fcntl(fd, F_SETLK, &lock) == -1) {
        perror("Unlock failed");
        exit(1);
    }
    printf("Lock released\n");
}

int main() {
    int fd = open("file.txt", O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("File open error");
        return 1;
    }

    read_lock(fd);

    // Critical section - multiple readers can access simultaneously
    char buf[100];
    ssize_t n = read(fd, buf, sizeof(buf)-1);
    if (n > 0) {
        buf[n] = '\0';
        printf("Read  %s\n", buf);
    }
    sleep(10); // Hold the lock for 10 seconds

    unlock(fd);

    close(fd);
    return 0;
}
