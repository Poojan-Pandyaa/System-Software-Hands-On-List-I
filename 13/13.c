/*
============================================================================
Name : 13.c
Author : Poojan Pandya
Description : Write a program to wait for a STDIN for 10 seconds using select. Write a proper print statement to
verify whether the data is available within 10 seconds or not (check in $man 2 select).
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/select.h>
#include <errno.h>
#include <string.h>

int main() {
    fd_set readfds;
    struct timeval timeout;
    int result;
    char buffer[1024];
    
    // Clear the set and add STDIN (file descriptor 0)
    FD_ZERO(&readfds); //set all bits to 0
    FD_SET(STDIN_FILENO, &readfds); //set bit 0 to 1
    
    // Set timeout to 10 seconds
    timeout.tv_sec = 10;
    timeout.tv_usec = 0;
    
    printf("Waiting for input from STDIN for 10 seconds...\n");
    printf("Please type something and press Enter (or just wait 10 seconds):\n");
    
    // Call select() to wait for input
    result = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout);
    
    if (result == -1) {
        // Error occurred
        perror("select() failed");
        return 1;
    } else if (result == 0) {
        // Timeout occurred - no input received within 10 seconds
        printf("Timeout: No data available on STDIN within 10 seconds\n");
        return 0;
    } else {
        // Data is available on STDIN
        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            printf("Data is available on STDIN!\n");
            
            // Read the input
            ssize_t bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);
            if (bytes_read > 0) {
                buffer[bytes_read] = '\0'; // Null-terminate the string
                printf("Received input: %s", buffer);
            } else if (bytes_read == -1) {
                perror("read() failed");
                return 1;
            }
        }
    }
    
    return 0;
}

/*
➜  SS cd /Users/poojanpandya/Documents/SS/13 && gcc -o 13 13.c
➜  13 ./13
Waiting for input from STDIN for 10 seconds...
Please type something and press Enter (or just wait 10 seconds):
hello
Data is available on STDIN!
Received input: hello

➜  13 cd /Users/poojanpandya/Documents/SS/13 && gcc -o 13 13.c
➜  13 ./13                                                    
Waiting for input from STDIN for 10 seconds...
Please type something and press Enter (or just wait 10 seconds):
Timeout: No data available on STDIN within 10 seconds
➜  13 
*/