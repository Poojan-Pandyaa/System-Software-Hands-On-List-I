/*
============================================================================
Name : 26b.c
Author : Poojan Pandya
Description : Write a program to execute an executable program.
                b. pass some input to an executable program. (for example execute an executable of $./a.out name)
Date: 7th Sept, 2025.
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
    pid_t pid;
    char *file = "./b";
    char *arg1 = "User";
    char *argv[] = {file, arg1, NULL};
    
    // Parent
    printf("About to execute code with input Params\n");
    
    pid = fork();
    
    if(pid == 0){
        // Child process - execute with arguments
        printf("Executing %s with params %s\n", file, arg1);
        
        // Replace current process with executable
        if(execv(file, argv) < 0) {
            perror("execv failed");
            return 1;
        }
        // This line never executes if execv succeeds
    }
    else {
        // Parent process - wait for child
        wait(NULL);
        printf("Child Execution completed\n");
    }
    
    return 0;
}

/*
➜  26 gcc -o b b.c
➜  26 gcc -o exec_with_input exec_with_input.c
➜  26 ./exec_with_input
About to execute code with input Params
Executing ./b with params User
Hello, User! This is program b.
Child Execution completed
*/