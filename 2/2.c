/*
============================================================================
Name : 2.c
Author : Poojan Pandya
Description : Write a simple program to execute in an infinite loop at the background. Go to /proc directory and
identify all the process related information in the corresponding proc directory.
Date: 7th Sep, 2025.
============================================================================
*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    while (1) {
        printf("\n--- Current Processes ---\n");
        // List all processes
        system("ps aux");
        sleep(5); // Wait 5 seconds
    }
    return 0;
}

/*
➜ gcc 2.c
➜ ./a.out &
➜  SS ps -p 9806 -o pid,ppid,uid,gid,vsz,rss,pcpu,pmem,time,stat,command
  PID  PPID   UID   GID      VSZ    RSS  %CPU %MEM      TIME STAT COMMAND
 9806  6711   501    20 410074848   1200   0.0  0.0   0:00.04 SN   ./a.out
➜  SS kill 9806
➜  [1]  + 9806 terminated  ./a.out
*/