/*
============================================================================
Name : 3.c
Author : Poojan Pandya
Description : Write a program to create a file and print the file descriptor value. Use creat ( ) system call
Date: 7th Sep, 2025.
============================================================================
*/

#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

int main() {
    int fd;
    const char *filename = "testfile.txt";
    mode_t mode = 0644;  // Read/write for owner, read for group and others
    
    printf("Creating file: %s\n", filename);
    
    // Use creat() system call to create a file
    fd = creat(filename, mode);
    
    if (fd == -1) {
        // Error occurred
        printf("Error creating file: %s\n", strerror(errno));
        return 1;
    }
    
    // Print the file descriptor value
    printf("File created successfully!\n");
    printf("File descriptor value: %d\n", fd);
    
    // Close the file descriptor
    if (close(fd) == -1) {
        printf("Error closing file: %s\n", strerror(errno));
        return 1;
    }
    
    printf("File closed successfully.\n");
    return 0;
}

/*
➜  SS ls
4.c                    mandatory_lock_write.c proc_monitor.c
a.out                  myhardlink.txt         readlock
details.txt            name                   softLink.c
hardLink.c             original.txt           writelock
mandatory_lock_read.c  proc_monitor
➜  SS gcc -o file_creation 4.c
➜  SS ./file_creation
Creating file: testfile.txt
File created successfully!
File descriptor value: 3
File closed successfully.
*/