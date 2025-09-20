/*
============================================================================
Name : 26b.c
Author : Poojan Pandya
Description : Write a program to execute an executable program.
                b. pass some input to an executable program. (for example execute an executable of $./a.out name)
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>

int main(int argc, char *argv[]) {
    if(argc > 1) {
        printf("Hello, %s! This is program b.\n", argv[1]);
    } else {
        printf("This is empty program b.\n");
    }
    
    return 0;
}