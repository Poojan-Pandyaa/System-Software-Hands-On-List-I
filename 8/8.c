/*
============================================================================
Name : 8.c
Author : Poojan Pandya
Description : Write a program to open a file in read only mode, read line by line and display each line as it is read.
Close the file when end of file is reached.
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // Check if filename is provided as command line argument
    if (argc != 2) { //Checks if exactly 2 arguments are provided (program name + filename)
        printf("Usage: %s <filename>\n", argv[0]);
        printf("Example: %s myfile.txt\n", argv[0]);
        return 1;
    }

    // Create a file pointer & open the specified file in read mode
    FILE *file = fopen(argv[1], "r");
    
    if (file == NULL) {
        // Print an error message if the file cannot be opened
        fprintf(stderr, "Error: Unable to open file '%s'!\n", argv[1]);
        fprintf(stderr, "Please check if the file exists and you have read permissions.\n");
        return 1;
    }

    printf("Reading file: %s\n", argv[1]);
    printf("Press Enter to read each line...\n");
    printf("--- File Contents ---\n");

    char line[1024];  // Buffer to store each line
    char input[10];   // Buffer for user input

    // Read each line from the file and display it immediately
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
        printf("Press Enter to continue...");
        fgets(input, sizeof(input), stdin);  // Wait for user to press Enter
    }

    // Close the file stream once all lines have been read
    fclose(file);
    printf("--- End of File ---\n");

    return 0;
}
/*
➜  SS gcc -o 8 8.c
?➜  SS ./8 8.txt
Reading file: 8.txt
Press Enter to read each line...
--- File Contents ---
This is line 1 of the test file.
Press Enter to continue...
This is line 2 with some content.
Press Enter to continue...
Line 3 contains numbers: 123, 456, 789.
Press Enter to continue...
This is the fourth line.
Press Enter to continue...
And finally, this is line 5.
Press Enter to continue...

Press Enter to continue...
--- End of File ---*/