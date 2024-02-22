#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

#define MSGSIZE 20

int main() {
    int pipefd[2];
    pid_t pid, grandchild_pid;
    char msg[MSGSIZE];

    // Create pipe
    if (pipe(pipefd) < 0) {
        fprintf(stderr, "pipe error");
        exit(1);
    }

    // Fork a child process
    if ((pid = fork()) < 0) {
        fprintf(stderr, "pipe error");
        exit(1);
    } else if (pid == 0) { // Child process
        // Fork a grandchild process
        if ((grandchild_pid = fork()) < 0) {
            fprintf(stderr, "pipe error");
            exit(1);
        } else if (grandchild_pid == 0) { // Grandchild process
            close(pipefd[1]);
            // Read message from parent through pipe
            read(pipefd[0], msg, MSGSIZE);
            printf("Grandchild process received: %s\n", msg);
            close(pipefd[0]);
        } else if (grandchild_pid > 0) { // Child process
            close(pipefd[0]);
            close(pipefd[1]);
            wait(NULL); // Wait for grandchild process to finish
        }
    } else if (pid > 0) {
        // Parent process
        close(pipefd[0]); // Close read end of pipe
        strcpy(msg, "hello grandchild");
        // Send message to grandchild through pipe
        write(pipefd[1], msg, strlen(msg) + 1);
        close(pipefd[1]);
        wait(NULL); // Wait for child process to finish
    }

    exit(0);
}
