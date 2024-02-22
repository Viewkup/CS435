#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXLINE 100

int main() {
    int n;
    int fd[2];
    pid_t pid;
    char line[MAXLINE];

    if (pipe(fd) < 0) {
        fprintf(stderr, "pipe error");
        exit(1);
    }

    if ((pid = fork()) < 0) {
        fprintf(stderr, "fork error");
        exit(1);
    } else if (pid > 0) { // parent process
        close(fd[0]);
        write(fd[1], "hello from parent\n", 18);
    } else if (pid == 0) { // child process
        close(fd[1]);
        n = read(fd[0], line, MAXLINE);
        write(STDOUT_FILENO, line, n);
    }
    exit(0);
}
