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

        read(fd1[0], msg, MSGSIZE); // read message from pipe1
        write(fd2[1], msg, strlen(msg)+1); // write message to pipe2

        exit(EXIT_SUCCESS);
    }

    // create child2
    if ((c2_pid = fork()) < 0) {
        fprintf(stderr, "fork c2 error");
        exit(1);
    } else if (c2_pid == 0) { // child2 process
        close(fd1[0]);
        close(fd1[1]);
        close(fd2[1]);

        // read message from pipe2
        read(fd2[0], msg, MSGSIZE);
        write(STDOUT_FILENO, msg, strlen(msg)+1);

        exit(EXIT_SUCCESS);
    }

    // parent process
    close(fd1[0]);
    close(fd2[0]);
    close(fd2[1]);
    // parent write massage to pipe1
    strcpy(msg, "hello from parent\n");
    write(fd1[1], msg, strlen(msg)+1);

    // wait for child process terminate
    wait(NULL);
    wait(NULL);

    exit(0);
}
