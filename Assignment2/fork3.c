#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>

int main() {

	pid_t pid; // variable for store pid
	int status; // variable for store status of process

	pid = fork(); // store fork return value to pid

	if (pid < 0) {
		fprintf(stderr, "Fork failed.\n");
	} else if (pid == 0) {
		printf("I am a child\n"); // child process
	} else if (pid > 0) {
		printf("I am parent\n"); // parent process
		waitpid(pid, &status, 0); // wait until child process terminate
		printf("finish\n"); // print finish after child process terminate
	}

	return 0;
}
