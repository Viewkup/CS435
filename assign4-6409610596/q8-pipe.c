#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

#define MSGSIZE 20

int main() {
    int fd1[2], fd2[2];
    pid_t c1_pid, c2_pid;
    char msg[MSGSIZE];

    // create pipe
    if (pipe(fd1) < 0 || pipe(fd2) < 0) {
        fprintf(stderr, "pipe error");
        exit(1);
    }

    // create chlid1
    if ((c1_pid = fork()) < 0) {
        fprintf(stderr, "fork c1 error");
        exit(1);
    } else if (c1_pid == 0) { // child1 process
        close(fd1[1]);
        close(fd2[0]);

        // duplicate pipe1[0] as STDIN
        if (dup2(fd1[0], STDIN_FILENO) != STDIN_FILENO) {
            fprintf(stderr, "dup2 error to stdin");
            exit(EXIT_FAILURE);
        }

        // duplicate pipe2[1] as STDOUT
        if (dup2(fd2[1], STDOUT_FILENO) == -1) {
            fprintf(stderr, "dup2 error to stdout");
            exit(EXIT_FAILURE);
        }

        // close unused pipe descriptors
        close(fd1[0]);
        close(fd2[1]);

        // execute /bin/cat
        execl("/bin/cat", "cat", NULL);
    }

    // create child2
    if ((c2_pid = fork()) < 0) {
        fprintf(stderr, "fork c2 error");
        exit(1);
    } else if (c2_pid == 0) { // child2 process
        close(fd1[0]);
        close(fd1[1]);
        close(fd2[1]);

        // Read message from pipe2
        read(fd2[0], msg, MSGSIZE);
        // Write message to stdout
        write(STDOUT_FILENO, msg, strlen(msg)+1);

        exit(EXIT_SUCCESS);
    }

    // parent process
    close(fd1[0]);
    close(fd2[0]);
    close(fd2[1]);

    // parent write message to pipe1
    strcpy(msg, "hello from parent\n");
    write(fd1[1], msg, strlen(msg) + 1);

    // wait for child process terminate
    wait(NULL);
    wait(NULL);

    exit(0);
}
