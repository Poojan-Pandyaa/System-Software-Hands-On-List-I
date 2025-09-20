/*
============================================================================
Name : 1hardlink.c
Author : Poojan Pandya
Description : Create the following types of a files using (i) shell command (ii) system call
                b. hard link (link system call)
Date: 7th Sept, 2025.
============================================================================
*/

#include <unistd.h>
#include <stdio.h>

int main() {
    const char *existingFile = "1.source.txt";                                      // Name/path of your existing file
    const char *newLink = "/Users/poojanpandya/Documents/SS/1.myhardlink.txt";      // Name for the hard link

    int result = link(existingFile, newLink);
    if(result == 0)
        printf("Hard link created successfully.\n");
    else
        perror("link");                                                             // Will print the error if it fails

    return 0;
}
/*
➜  1 gcc -o hardlink 1.hardlink.c
➜  1 ./hardlink 
Hard link created successfully.
➜  1 ls -l 1.source.txt
-rw-r--r--  2 poojanpandya  staff  32 Sep  7 09:36 1.source.txt
➜  1 ls -li source.txt /Users/poojanpandya/Documents/SS/1.myhardlink.txt
36133167 -rw-r--r--  2 poojanpandya  staff  32 Sep  7 09:36 /Users/poojanpandya/Documents/SS/1.myhardlink.txt
36133167 -rw-r--r--  2 poojanpandya  staff  32 Sep  7 09:36 1.source.txt
*/