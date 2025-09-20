/*
============================================================================
Name : 11.c
Author : Poojan Pandya
Description : Write a program to open a file, duplicate the file descriptor and append the file with both the
descriptors and check whether the file is updated properly or not.
a. use dup
b. use dup2
c. use fcntl
Date: 7th Sept, 2025.
============================================================================
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
int main(int argc, char *argv[])
{
    int filedesc = open(argv[1], O_RDONLY);
    printf("Original Value of FD is : %d\n", filedesc);

    int dup_filedesc = dup(filedesc);
    printf("New Value of FD using dup() system call is : %d\n", dup_filedesc);

    int dup2_filedesc = dup2(filedesc, 9);
    printf("New Value of FD using dup2() system call is : %d\n", dup2_filedesc);

    int fcntl_filedesc = fcntl(filedesc, F_DUPFD, 9);
    printf("New Value of FD in fntl() system call is : %d\n", fcntl_filedesc);

    return 0;
}

/*
➜  11 gcc 11.c             
➜  11 ./a.out test_dup.txt 
Original Value of FD is : 3
New Value of FD using dup() system call is : 4
New Value of FD using dup2() system call is : 9
New Value of FD in fntl() system call is : 10
*/