/*
============================================================================
Name : 1fifo.c
Author : Poojan Pandya
Description : Create the following types of a files using (i) shell command (ii) system call
                c. FIFO (mkfifo Library Function or mknod system call)
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <sys/stat.h>

int main() {
    if (mkfifo("myfifo2", 0666) == -1) {
        perror("mkfifo");
    } else {
        printf("FIFO created: myfifo2\n");
    }
    return 0;
}

/*
➜  1 gcc fifo.c 
➜  1 ./a.out
FIFO created: myfifo2
*/