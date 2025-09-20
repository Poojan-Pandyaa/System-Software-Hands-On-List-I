/*
============================================================================
Name : 5.c
Author : Poojan Pandya
Description : Write a program to create five new files with infinite loop. Execute the program in the background
and check the file descriptor table at /proc/pid/fd.
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <fcntl.h>    // for open()
#include <unistd.h>   // for close(), sleep()
#include <stdlib.h>   // for exit()

int main() {
    int fd[5];
    char filename[20];

    // Create 5 files and store their FDs
    for (int i = 0; i < 5; i++) {
        snprintf(filename, sizeof(filename), "file%d.txt", i+1);
        fd[i] = open(filename, O_CREAT | O_RDWR, 0644);
        if (fd[i] == -1) {
            perror("open");
            exit(1);
        }
        printf("Created %s with file descriptor: %d\n", filename, fd[i]);
    }

    printf("Process PID: %d\n", getpid());

    while (1) {
        sleep(10);  // avoid busy CPU loop
    }

    return 0;
}

/*
➜  5 gcc 5.c
➜  5 ./a.out &
[1] 17694
Created file1.txt with file descriptor: 3                                                                                           
Created file2.txt with file descriptor: 4
Created file3.txt with file descriptor: 5
Created file4.txt with file descriptor: 6
Created file5.txt with file descriptor: 7
Process PID: 17694
➜  5 lsof -p 17694
COMMAND   PID         USER   FD   TYPE DEVICE SIZE/OFF                NODE NAME
a.out   17694 poojanpandya  cwd    DIR   1,16      288            33891222 /Users/poojanpandya/Documents/SS/5
a.out   17694 poojanpandya  txt    REG   1,16    33768            41414360 /Users/poojanpandya/Documents/SS/5/a.out
a.out   17694 poojanpandya  txt    REG   1,16  2299264 1152921500312555984 /usr/lib/dyld
a.out   17694 poojanpandya    0u   CHR   16,3   0t4164                 753 /dev/ttys003
a.out   17694 poojanpandya    1u   CHR   16,3   0t4164                 753 /dev/ttys003
a.out   17694 poojanpandya    2u   CHR   16,3   0t4164                 753 /dev/ttys003
a.out   17694 poojanpandya    3u   REG   1,16        0            41414382 /Users/poojanpandya/Documents/SS/5/file1.txt
a.out   17694 poojanpandya    4u   REG   1,16        0            41414383 /Users/poojanpandya/Documents/SS/5/file2.txt
a.out   17694 poojanpandya    5u   REG   1,16        0            41414384 /Users/poojanpandya/Documents/SS/5/file3.txt
a.out   17694 poojanpandya    6u   REG   1,16        0            41414385 /Users/poojanpandya/Documents/SS/5/file4.txt
a.out   17694 poojanpandya    7u   REG   1,16        0            41414386 /Users/poojanpandya/Documents/SS/5/file5.txt
➜  5 
*/