#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

void createGen(int gen, int maxGen) {
    pid_t pid;
    int status;

    if (gen < maxGen) {
        pid = fork();

        if (pid < 0) {
            fprintf(stderr, "Fork failed in Gen%d.\n", gen);
            return;
        } else if (pid == 0) {
            // Child process
            createGen(gen + 1, maxGen);
            if (gen == maxGen - 1) {
                // Last Generation (gen n)
                printf("My PID is %d, Parent PID is %d\n", getpid(), getppid());
            }
            return;
        } else if (pid > 0) {
            // Parent process
            waitpid(pid, &status, 0); // wait for its child terminate
            printf("My PID is %d, Parent PID is %d\n", getpid(), getppid());
        }
    }
}

int main() {
    int n = 5; // assign max generation
    createGen(0, n); // Start creating processes from Gen1 to Gen5
    return 0;
}
