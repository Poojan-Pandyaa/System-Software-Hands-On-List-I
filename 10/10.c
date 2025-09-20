/*
============================================================================
Name : 10.c
Author : Poojan Pandya
Description : Write a program to open a file with read write mode, write 10 bytes, move the file pointer by 10
bytes (use lseek) and write again 10 bytes.
a. check the return value of lseek
b. open the file with od and check the empty spaces in between the data.
Date: 7th Sept, 2025.
============================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>

int main(int argc, char *argv[]){
    int fd;
    ssize_t bytes_written;
    off_t seek_result;
    
    // Data to write (10 bytes each)
    char data1[] = "ABCDEFGHIJ";  // 10 bytes
    char data2[] = "KLMNOPQRST";  // 10 bytes
    
    // Open file in read-write mode, create if doesn't exist, truncate if exists
    fd = open("testfile.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if(fd == -1) {
        perror("Error opening file");
        return 1;
    }
    
    printf("File opened successfully with fd: %d\n", fd);
    
    // Write first 10 bytes
    bytes_written = write(fd, data1, 10);
    if(bytes_written == -1) {
        perror("Error writing first data");
        close(fd);
        return 1;
    }
    printf("First write: %zd bytes written\n", bytes_written);
    
    // Use lseek to move file pointer by 10 bytes from current position
    seek_result = lseek(fd, 10, SEEK_CUR);
    if(seek_result == -1) {
        perror("Error in lseek");
        close(fd);
        return 1;
    }
    printf("lseek result: %lld (new position from start of file)\n", seek_result);
    
    // Write second 10 bytes
    bytes_written = write(fd, data2, 10);
    if(bytes_written == -1) {
        perror("Error writing second data");
        close(fd);
        return 1;
    }
    printf("Second write: %zd bytes written\n", bytes_written);
    
    // Get final file size
    off_t final_size = lseek(fd, 0, SEEK_END);
    printf("Final file size: %lld bytes\n", final_size);
    
    close(fd);
    return 0;
}

/*
➜  10 gcc -o 10 10.c
➜  10 ./10
File opened successfully with fd: 3
First write: 10 bytes written
lseek result: 20 (new position from start of file)
Second write: 10 bytes written
Final file size: 30 bytes
➜  10 od -c testfile.txt                        
0000000    A   B   C   D   E   F   G   H   I   J  \0  \0  \0  \0  \0  \0
0000020   \0  \0  \0  \0   K   L   M   N   O   P   Q   R   S   T        
0000036
*/