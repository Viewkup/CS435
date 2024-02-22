#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main() {
    int fd[2];
    pid_t pid;
    char buffer[BUFFER_SIZE];

    // create pipe
    if (pipe(fd) < 0) {
        perror("pipe error");
        exit(1);
    }

    // fork child process
    if ((pid = fork()) < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) { //child process
        close(fd[1]);

        // duplicate read of pipe to stdin
        if (dup2(fd[0], STDIN_FILENO) != STDIN_FILENO) {
            perror("dup2 error to stdin");
            exit(1);
        }
        close(fd[0]);

        // execute wc -l command
        execlp("wc", "wc", "-l", NULL);
        perror("exec error");
        exit(1);
    } else { // parent process
        close(fd[0]);

        // open the file for reading
        FILE *file = fopen("data.txt", "r");
        if (file == NULL) {
            perror("File opening failed");
            exit(1);
        }

        // read data from file and write to pipe
        size_t bytes_read;
        while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
            if (write(fd[1], buffer, bytes_read) == -1) {
                perror("Write to pipe failed");
                exit(1);
            }
        }
        if (fclose(file) != 0) {
            perror("File closing failed");
            exit(1);
        }

        close(fd[1]);

        // wait for child process terminate
        wait(NULL);
    }

    exit(0);
}
