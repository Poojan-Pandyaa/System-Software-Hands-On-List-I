/*
============================================================================
Name : 7.c
Author : Poojan Pandya
Description : Write a program to copy file1 into file2 ($cp file1 file2).
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <stdlib.h> // For exit()

int main()
{
    FILE *fptr1, *fptr2;
    char filename[100];
    int c;

    printf("Enter the filename to open for reading: ");
    scanf("%s", filename);

    // Open one file for reading
    fptr1 = fopen(filename, "r");
    if (fptr1 == NULL)
    {
        printf("Cannot open file %s\n", filename);
        exit(1);
    }

    printf("Enter the filename to open for writing: ");
    scanf("%s", filename);

    // Open another file for writing
    fptr2 = fopen(filename, "w");
    if (fptr2 == NULL)
    {
        printf("Cannot open file %s\n", filename);
        exit(1);
    }

    // Read contents from file
    while ((c = fgetc(fptr1)) != EOF)
    {
        fputc(c, fptr2);
    }

    printf("Contents copied to %s\n", filename);

    fclose(fptr1);
    fclose(fptr2);
    return 0;
}

/*
➜  SS cat file1.txt
Hello This is File 1

➜  SS cat file2.txt
Hello This is File 2
Helloooooooo

➜  SS gcc 7.c
➜  SS ./a.out
Enter the filename to open for reading: file1.txt
Enter the filename to open for writing: file2.txt
Contents copied to file2.txt
➜  SS cat file2.txt
Hello This is File 1

➜  SS cat file1.txt
Hello This is File 1

➜  SS
*/