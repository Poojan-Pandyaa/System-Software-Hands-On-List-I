/*
============================================================================
Name : 29.c
Author : Poojan Pandya
Description : Write a program to get scheduling policy and modify the scheduling policy (SCHED_FIFO,SCHED_RR).
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <pthread.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

void print_policy(int policy)
{
    switch (policy)
    {
    case SCHED_FIFO:
        printf("FIFO is using\n");
        break;
    case SCHED_RR:
        printf("RR is using\n");
        break;
    case SCHED_OTHER:
        printf("Other policy is using\n");
        break;
    default:
        printf("Unknown Policy is using\n");
    }
}

int main()
{
    pthread_t thread;
    struct sched_param param;
    int policy, result;

    thread = pthread_self();
    policy = pthread_getschedparam(thread, &policy, &param);
    if (policy < 0)
    {
        printf("Error Number : %d\n", errno);
        printf("%s\n", strerror(errno));
        exit(-1);
    }

    printf("Current Policy : ");
    print_policy(policy);

    policy = SCHED_RR;
    result = pthread_setschedparam(thread, policy, &param);
    if (result != 0)
    {
        printf("Error Number : %d\n", errno);
        printf("%s\n", strerror(errno));
        exit(-1);
    }
    printf("Scheduling policy changed to RR\n");

    policy = SCHED_FIFO;
    result = pthread_setschedparam(thread, policy, &param);
    if (result != 0)
    {
        printf("Error Number : %d\n", errno);
        printf("%s\n", strerror(errno));
        exit(-1);
    }
    printf("Scheduling policy changed to FIFO\n");

    return 0;
}
/*
➜  29 gcc 29.c 
➜  29 ./a.out
Current Policy : Unknown Policy is using
Scheduling policy changed to RR
Scheduling policy changed to FIFO
*/