/*
============================================================================
Name : 12.c
Author : Poojan Pandya
Description : Write a program to find out the opening mode of a file. Use fcntl.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int fd = open(argv[1], O_RDONLY);

    int flag = fcntl(fd, F_GETFL);
    printf("Original flags: %d\n", flag);

    int check = flag & O_ACCMODE;
    if (check == 0)
        printf("Current Mode is Read Only Mode\n");
    else if (check == 1)
        printf("Current Mode is Write Only Mode\n");
    else if (check == 2)
        printf("Current Mode is Read Write Mode\n");
    return 0;
}
/*
➜  12 gcc 12.c
➜  12 ./a.out example.txt 
Original flags: 0
Current Mode is Read Only Mode
*/