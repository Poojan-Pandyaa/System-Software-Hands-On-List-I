/*
============================================================================
Name : 30.c
Author : Poojan Pandya
Description : Write a program to run a script at a specific time using a Daemon process.
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>
#include <string.h>
#define HOUR 21
#define MIN 35
#define PATH_TO_FILE "/Users/poojanpandya/Documents/SS/30/sript.sh"

int main()
{
    time_t now;
    struct tm *t;
    int result;

    while (1)
    {
        now = time(NULL);
        t = localtime(&now);
        if (t->tm_hour == HOUR && t->tm_min == MIN)
        {
            printf("Running Script File\n");
            fflush(stdout);
            result = system(PATH_TO_FILE);
            if (result < 0)
            {
                printf("Error Number : %d\n", errno);
                printf("%s\n", strerror(errno));
                exit(-1);
            }
            sleep(10);
        }
        else
        {
            sleep(1);
        }
    }

    return 0;
}

/*
➜  30 gcc 30.c
➜  30 ./a.out
Running Script File
Hello User!!!!
*/