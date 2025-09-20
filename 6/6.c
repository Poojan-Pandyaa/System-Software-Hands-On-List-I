/*
============================================================================
Name : 6.c
Author : Poojan Pandya
Description : Write a program to take input from STDIN and display on STDOUT. Use only read/write system calls
Date: 7th Sept, 2025.
============================================================================
*/

#include <unistd.h>
#include <stdlib.h>

int main(){
    char buffer[1024];
    ssize_t bytes_reads;

    // Read from STDIN (file descriptor 0)
    bytes_reads = read(0, buffer, sizeof(buffer)-1);

    // Check if read was successful
    if(bytes_reads == -1){
        //error occurred
        write(2, "Errror reading input\n", 20);
        exit(1);
    }

    //Write to STDOUT (file descriptor 1)
    write(1, buffer, bytes_reads);

    return 0;

}

/*
➜  ~ cd Documents/SS
➜  SS gcc 6.c
➜  SS ./a.out
Heeloooo Wnd,jsan d,nadk,na,dm
Heeloooo Wnd,jsan d,nadk,na,dm
➜  SS
*/