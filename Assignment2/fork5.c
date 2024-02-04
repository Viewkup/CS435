#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>

int main() {

	pid_t pid;
	int status;
	char* args[] = {"-l", "-r", "-g", "-k", "-i", "-t", "-R", NULL};

	pid = fork();

	if (pid < 0) {
		fprintf(stderr, "Fork failed.\n");
	} else if (pid == 0) {
		printf("I am a child\n"); // child process
		execv("/bin/ls", args);
	} else if (pid > 0) {
		printf("I am parent\n"); // parent process
		waitpid(pid, &status, 0);
		printf("finish\n");
	}

	return 0;
}
