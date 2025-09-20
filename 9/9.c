/*
============================================================================
Name : 9.c
Author : Poojan Pandya
Description : Write a program to print the following information about a given file.
a. inode
b. number of hard links
c. uid
d. gid
e. size
f. block size
g. number of blocks
h. time of last access
i. time of last modification
j. time of last change
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

int main(int argc, char *argv[]) {
    struct stat file_stat;
    struct passwd *pwd;
    struct group *grp;
    
    // Check if filename is provided as command line argument
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        printf("Example: %s testfile.txt\n", argv[0]);
        return 1;
    }
    
    // Get file information using stat()
    if (stat(argv[1], &file_stat) == -1) {
        perror("Error getting file information");
        return 1;
    }
    
    printf("File Information for: %s\n", argv[1]);
    printf("================================\n");
    printf("a. Inode number: %lu\n", (unsigned long)file_stat.st_ino);
    printf("b. Number of hard links: %lu\n", (unsigned long)file_stat.st_nlink);
    printf("c. User ID (UID): %u", file_stat.st_uid);
    pwd = getpwuid(file_stat.st_uid);
    if (pwd != NULL) {
        printf(" (%s)", pwd->pw_name);
    }

    printf("\n");

    printf("d. Group ID (GID): %u", file_stat.st_gid);
    grp = getgrgid(file_stat.st_gid);
    if (grp != NULL) {
        printf(" (%s)", grp->gr_name);
    }

    printf("\n");
    
    printf("e. File size: %ld bytes\n", (long)file_stat.st_size);
    printf("f. Block size: %lu bytes\n", (unsigned long)file_stat.st_blksize);
    printf("g. Number of blocks: %lu\n", (unsigned long)file_stat.st_blocks);
    printf("h. Time of last access: %s", ctime(&file_stat.st_atime));
    printf("i. Time of last modification: %s", ctime(&file_stat.st_mtime));
    printf("j. Time of last change: %s", ctime(&file_stat.st_ctime));
    
    return 0;
}

/*
➜  SS cd 9
➜  9 gcc 9.c
➜  9 ./a.out
Usage: ./a.out <filename>
Example: ./a.out testfile.txt
➜  9 ./a.out testfile.txt
File Information for: testfile.txt
================================
a. Inode number: 27788026
b. Number of hard links: 1
c. User ID (UID): 501 (poojanpandya)
d. Group ID (GID): 20 (staff)
e. File size: 0 bytes
f. Block size: 4096 bytes
g. Number of blocks: 0
h. Time of last access: Wed Aug 20 00:05:56 2025
i. Time of last modification: Wed Aug 20 00:05:56 2025
j. Time of last change: Sat Aug 30 22:12:26 2025
➜  9
*/