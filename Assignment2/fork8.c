#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {

    pid_t pid;

    for (int i = 0; i < 19; i++) {
	pid = fork();

        if (pid < 0) {
            fprintf(stderr, "Fork failed.\n");
            return 1;
        } else if (pid == 0) {
            // Child process
	    printf("My PID is %d, Parent PID is %d\n", getpid(), getppid());
	    return 0; // Child terminates after printing
        } else if (pid > 0) {
            // Parent process
            int status;
            waitpid(pid, &status, 0); // wait for its child process
	}
    }

    return 0;
}
