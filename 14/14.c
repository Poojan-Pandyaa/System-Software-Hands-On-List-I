/*
============================================================================
Name : 14.c
Author : Poojan Pandya
Description : Write a program to find the type of a file.
a. Input should be taken from command line.
b. program should be able to identify any type of a file.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    struct stat file_stat;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    char *file_path = argv[1];

    if (stat(file_path, &file_stat) == -1) {
        perror("Error getting file information");
        return 1;
    }

    printf("File: %s\n", file_path);
    printf("Type: ");

    if (S_ISREG(file_stat.st_mode)) {
        printf("Regular file");
    }
    else if (S_ISDIR(file_stat.st_mode)) {
        printf("Directory");
    }
    else if (S_ISLNK(file_stat.st_mode)) {
        printf("Symbolic link");
    }
    else if (S_ISFIFO(file_stat.st_mode)) {
        printf("Named pipe (FIFO)");
    }
    else if (S_ISSOCK(file_stat.st_mode)) {
        printf("Socket");
    }
    else if (S_ISCHR(file_stat.st_mode)) {
        printf("Character device");
    }
    else if (S_ISBLK(file_stat.st_mode)) {
        printf("Block device");
    }
    else {
        printf("Unknown file type");
    }

    printf("\n");

    return 0;
}

/*
➜  14 echo "This is a regular text file" > test_regular.txt
➜  14 mkdir test_directory
➜  14 ln -s test_regular.txt test_symlink
➜  14 mkfifo test_fifo
➜  14 touch test_empty_file
➜  14 ./14 test_regular.txt
File: test_regular.txt
Type: Regular file (Text file)
Size: 28 bytes
Permissions: 644
Owner ID: 501
Group ID: 20
➜  14 ./14 test_directory
File: test_directory
Type: Directory
Size: 64 bytes
Permissions: 755
Owner ID: 501
Group ID: 20
➜  14 ./14 test_symlink
File: test_symlink
Type: Regular file
Size: 28 bytes
Permissions: 644
Owner ID: 501
Group ID: 20
➜  14 ./14 test_fifo
File: test_fifo
Type: Named pipe (FIFO)
Size: 0 bytes
Permissions: 644
Owner ID: 501
Group ID: 20
➜  14 ./14 test_empty_file
File: test_empty_file
Type: Regular file
Size: 0 bytes
Permissions: 644
Owner ID: 501
Group ID: 20
➜  14 ./14 /dev/null
File: /dev/null
Type: Character device
Size: 0 bytes
Permissions: 666
Owner ID: 0
Group ID: 0
➜  14 ./14 /dev/disk0
File: /dev/disk0
Type: Block device
Size: 0 bytes
Permissions: 640
Owner ID: 0
Group ID: 5
➜  14 ./14 14.c
File: 14.c
Type: Regular file (C source file)
Size: 1181 bytes
Permissions: 644
Owner ID: 501
Group ID: 20
*/