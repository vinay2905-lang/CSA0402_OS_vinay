#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    printf("Before fork: My PID is %d\n\n", getpid());

    // Create a new process
    pid = fork();

    if (pid < 0) {
        // Error occurred
        fprintf(stderr, "Fork Failed\n");
        return 1;
    } else if (pid == 0) {
        // Child process
        printf("--- CHILD PROCESS ---\n");
        printf("I am the child process.\n");
        printf("My PID (getpid()): %d\n", getpid());
        printf("My Parent's PID (getppid()): %d\n", getppid());
        printf("---------------------\n\n");
    } else {
        // Parent process
        // Wait for child to complete to keep output clean and ordered
        wait(NULL);
        
        printf("--- PARENT PROCESS ---\n");
        printf("I am the parent process.\n");
        printf("My PID (getpid()): %d\n", getpid());
        printf("My Child's PID (returned by fork()): %d\n", pid);
        printf("----------------------\n");
    }

    return 0;
}
