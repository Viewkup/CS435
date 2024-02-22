#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

#define MSGSIZE 10

int main() {
    int fd1[2], fd2[2];
    pid_t c1_pid, c2_pid;
    char msg[MSGSIZE];

    if (pipe(fd1) < 0 || pipe(fd2) < 0) {
        fprintf(stderr, "pipe error");
        exit(1);
    }

    // child1 send "ping" to child2 through pipe1
    if ((c1_pid = fork()) < 0) {
        fprintf(stderr, "fork c1 error");
        exit(1);
    } else if (c1_pid == 0) {
        close(fd1[0]);
        close(fd2[1]);

        // send message to child2
        strcpy(msg, "ping");
        write(fd1[1], msg, MSGSIZE);

        read(fd2[0], msg, MSGSIZE); // read message from child2
        write(STDOUT_FILENO, msg, MSGSIZE);

        exit(EXIT_SUCCESS);
    }

    // child2 send "pong" to child1 through pipe2
    if ((c2_pid = fork()) < 0) {
        fprintf(stderr, "fork c2 error");
        exit(1);
    } else if (c2_pid == 0) {
        close(fd1[1]);
        close(fd2[0]);

        // send message to child1
        strcpy(msg, "pong");
        write(fd2[1], msg, MSGSIZE);

        exit(EXIT_SUCCESS);
    }

    // parent process
    close(fd1[0]);
    close(fd1[1]);
    close(fd2[0]);
    close(fd2[1]);

    wait(NULL);
    wait(NULL);

    exit(0);
}
