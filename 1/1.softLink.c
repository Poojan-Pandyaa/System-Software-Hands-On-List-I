/*
============================================================================
Name : 1softLink.c
Author : Poojan Pandya
Description : Create the following types of a files using (i) shell command (ii) system call
                a. soft link (symlink system call)
Date: 7th Sept, 2025.
============================================================================
*/

#include <unistd.h>
#include <stdio.h>

int main() {
    const char *target = "/Users/poojanpandya/Documents/SS/1.my_symlink.txt";
    const char *linkpath = "/Users/poojanpandya/Documents/SS/1/1.original.txt";

    int result = symlink(target, linkpath);
    if (result == 0)
        printf("Symbolic link created successfully.\n");
    else
        perror("symlink");
    return 0;
}
/*
➜  1 gcc -o softlink 1.softlink.c
➜  1 ./softlink
Symbolic link created successfully.
➜  1 ls -l /Users/poojanpandya/Documents/SS/1/1.original.txt
lrwxr-xr-x  1 poojanpandya  staff  47 Sep  7 09:42 /Users/poojanpandya/Documents/SS/1/1.original.txt -> /Users/poojanpandya/Documents/SS/1.my_symlink.txt
*/