/*
============================================================================
Name : 16.c
Author : Poojan Pandya
Description : Write a program to perform mandatory locking.
b. Implement read lock
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

void write_lock(int fd) {
    struct flock lock;
    lock.l_type = F_WRLCK;       // Write lock
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;            // Beginning of the file
    lock.l_len = 0;              // Lock the whole file

    if (fcntl(fd, F_SETLKW, &lock) == -1) { // Blocking lock
        perror("Write Lock failed");
        exit(1);
    }
    printf("Write lock acquired\n");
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

    write_lock(fd);

    // Critical section - only this process can write
    write(fd, "Data written with write lock", 28);
    sleep(10); // Hold the lock for 10 seconds

    unlock(fd);

    close(fd);
    return 0;
}
/*
➜  16 gcc -o write_lock write_lock.c
➜  16 gcc -o read_lock read_lock.c

➜  16 ./write_lock &
./read_lock
[1] 1996
Write lock acquired
Lock released
Read lock acquired
Read  Data written with write lock
[1]  + 1996 done       ./write_lock
Lock released

➜  16 ./read_lock &
./read_lock &
./write_lock
[1] 2015
[2] 2016
Read lock acquired
Read lock acquired
Read  Data written with write lock
Read  Data written with write lock
Lock released
Lock released
Write lock acquired
[2]  + 2016 done       ./read_lock
[1]  + 2015 done       ./read_lock
Lock released
*/