/*
============================================================================
Name : 17.c
Author : Poojan Pandya
Description : Write a program to simulate online ticket reservation. Implement write lock
Write a program to open a file, store a ticket number and exit.
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

struct {
    int ticket_no;
} db;

int main() {
    int fd;
    
    db.ticket_no = 10;
    
    // Create and write to file
    fd = open("db", O_CREAT | O_RDWR, 0744);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    
    write(fd, &db, sizeof(db));
    close(fd);
    
    // Read from file
    fd = open("db", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    
    read(fd, &db, sizeof(db));
    printf("Ticket no: %d\n", db.ticket_no);
    close(fd);
    
    return 0;
}
