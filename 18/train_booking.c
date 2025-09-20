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
#include <string.h>

struct {
    int train_num;
    int ticket_count;
} db;

int main() {
    int fd, input;
    
    fd = open("record.txt", O_RDWR);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    
    printf("Select train number: 1, 2, 3\n");
    scanf("%d", &input);
    
    struct flock lock;
    memset(&lock, 0, sizeof(lock));
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = (input - 1) * sizeof(db);
    lock.l_len = sizeof(db);
    
    printf("Before entering critical section\n");
    fcntl(fd, F_SETLKW, &lock);
    
    lseek(fd, (input - 1) * sizeof(db), SEEK_SET);
    read(fd, &db, sizeof(db));
    
    printf("Current ticket count for train %d: %d\n", 
           db.train_num, db.ticket_count);
    
    db.ticket_count++;
    
    lseek(fd, (input - 1) * sizeof(db), SEEK_SET);
    write(fd, &db, sizeof(db));
    
    printf("Press enter to book ticket and unlock\n");
    getchar();
    getchar();
    
    lock.l_type = F_UNLCK;
    fcntl(fd, F_SETLK, &lock);
    
    printf("Ticket booked! New count: %d\n", db.ticket_count);
    
    close(fd);
    return 0;
}

/*
➜  18 gcc -o create_records create_records.c
➜  18 gcc -o train_booking train_booking.c
➜  18 ./create_records
Created record.txt with 3 train records
➜  18 ./train_booking
Select train number: 1, 2, 3
1
Before entering critical section
Current ticket count for train 1: 0
Press enter to book ticket and unlock

Ticket booked! New count: 1
➜  18 
*/