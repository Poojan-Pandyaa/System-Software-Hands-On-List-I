/*
============================================================================
Name : 4.c
Author : Poojan Pandya
Description : Write a program to open an existing file with read write mode. Try O_EXCL flag also
Date : 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

int main()
{
    int fd1;
    fd1 = open("test.c", O_CREAT | O_RDWR | O_EXCL, 0644);
    if (fd1 != -1)
    {
        printf("Files Exist!\n");
    }
    else
    {
        printf("Error Number : %d\n", errno);
        printf("%s\n", strerror(errno));
    }

    write(fd1, "hello WOrld", 11);

    return 0;
}



/*
➜  4 gcc 4.c 
➜  4 ./a.out
Files Exist!
*/