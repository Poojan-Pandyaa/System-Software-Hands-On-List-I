/*
============================================================================
Name : 19.c
Author : Poojan Pandya
Description : Write a program to find out time taken to execute getpid system call. Use time stamp counter.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char *argv[])
{
    struct timespec start_time, end_time;
    timespec_get(&start_time, TIME_UTC);
    getpid();
    timespec_get(&end_time, TIME_UTC);
    double time_taken = ((end_time.tv_sec - start_time.tv_sec) * 1e9) + (end_time.tv_nsec - start_time.tv_nsec);
    printf("Time taken by getpid() system call is: %1f nano seconds\n", time_taken);
}

/*
➜  19 gcc 19.c
➜  19 ./a.out
Time taken by getpid() system call is: 9.000000 nano seconds
*/