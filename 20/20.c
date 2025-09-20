/*
============================================================================
Name : 20.c
Author : Poojan Pandya
Description :  Find out the priority of your running program. Modify the priority with nice command.
Date: 7th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Running process with PID: %d\n", getpid());
    while (1) {
        sleep(5); // keep alive so you can inspect it
    }
    return 0;
}

/*
➜  20 gcc -o nice 20.c
➜  20 ./nice
Running process with PID: 2832

➜  ~ ps -fl
  UID   PID  PPID   C STIME   TTY           TIME CMD           F PRI NI       SZ    RSS WCHAN     S             ADDR
  501  1411  1409   0 10:42AM ttys000    0:00.39 -zsh       4006  31  0 410940512   5632 -      S                   0
  501  2832  1411   0 12:09PM ttys000    0:00.01 ./nice     4006  31  0 410593024   1168 -      S+                  0
  501  2840  2839   0 12:09PM ttys001    0:00.04 -zsh       4006  31  0 410765296   5808 -      S                   0
➜  ~ ps -fl -p 2832
  UID   PID  PPID   C STIME   TTY           TIME CMD           F PRI NI       SZ    RSS WCHAN     S             ADDR
  501  2832  1411   0 12:09PM ttys000    0:00.01 ./nice     4006  31  0 410593024   1168 -      S+                  0
➜  ~ renice 10 -p 2832
➜  ~ ps -fl -p 2832
  UID   PID  PPID   C STIME   TTY           TIME CMD           F PRI NI       SZ    RSS WCHAN     S             ADDR
  501  2832  1411   0 12:09PM ttys000    0:00.01 ./nice     4006  31 10 410593024   1168 -      SN+                 0
➜  ~ renice -5 -p 2832
renice: 2832: setpriority: Permission denied
➜  ~ sudo renice -5 -p 2832
Password:
➜  ~ ps -fl -p 2832
  UID   PID  PPID   C STIME   TTY           TIME CMD           F PRI NI       SZ    RSS WCHAN     S             ADDR
  501  2832  1411   0 12:09PM ttys000    0:00.01 ./nice     4006  31 -5 410593024   1168 -      S<+                 0
➜  ~
*/