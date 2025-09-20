/*
============================================================================
Name : 26a.c
Author : Poojan Pandya
Description : Write a program to execute an executable program.
                a. use some executable program
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Hello! I am the target executable program.\n");
    printf("My PID is: %d\n", getpid());
    printf("Target program is running successfully!\n");
    return 69;  // Return specific exit code shows program executed successfully 
                // but with a distinguishable return value
}