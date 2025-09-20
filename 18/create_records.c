/*
============================================================================
Name : 18.c
Author : Poojan Pandya
Description : Write a program to perform Record locking.
a. Implement write lock
b. Implement read lock
Create three records in a file. Whenever you access a particular record, first lock it then modify/access
to avoid race condition.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

struct {
    int train_num;
    int ticket_count;
} db[3];

int main() {
    int i, fd;
    
    for (i = 0; i < 3; i++) {
        db[i].train_num = i + 1;
        db[i].ticket_count = 0;
    }
    
    fd = open("record.txt", O_RDWR | O_CREAT, 0644);
    write(fd, db, sizeof(db));
    close(fd);
    
    printf("Created record.txt with 3 train records\n");
    return 0;
}
