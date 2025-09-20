/*
============================================================================
Name : 17.c
Author : Poojan Pandya
Description : Write a program to simulate online ticket reservation. Write a separate program, to
open the file, implement write lock, read the ticket number, increment the number and print
the new ticket number then close the file.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

struct {
    int ticket_no;
} db;

int main() {
    struct flock lock;
    int fd;
    
    fd = open("db", O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    
    // Initialize db if file is empty
    if (read(fd, &db, sizeof(db)) == 0) {
        db.ticket_no = 0;
        write(fd, &db, sizeof(db));
    }
    
    // Setup lock structure
    memset(&lock, 0, sizeof(lock));
    lock.l_type = F_WRLCK;      // Write lock
    lock.l_whence = SEEK_SET;   // From beginning of file
    lock.l_start = 0;           // Start from byte 0
    lock.l_len = 0;             // Lock entire file
    
    printf("Before entering critical section\n");
    
    // Acquire blocking write lock
    fcntl(fd, F_SETLKW, &lock);
    
    printf("Inside the critical section\n");
    
    // Read current ticket number
    lseek(fd, 0, SEEK_SET);
    read(fd, &db, sizeof(db));
    printf("Current ticket number: %d\n", db.ticket_no);
    
    // Increment ticket number
    db.ticket_no++;
    
    // Write back updated ticket number
    lseek(fd, 0, SEEK_SET);
    write(fd, &db, sizeof(db));
    
    printf("Press enter to unlock\n");
    getchar();
    
    // Unlock the file
    lock.l_type = F_UNLCK;
    fcntl(fd, F_SETLK, &lock);
    
    printf("Exited critical section\n");
    close(fd);
    return 0;
}

/*
➜  17 gcc -o data database.c 
➜  17 gcc -o ticket ticket_counter.c 
➜  17 ./ticket 
Before entering critical section
Inside the critical section
Current ticket number: 0
Press enter to unlock

Exited critical section
*/