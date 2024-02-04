#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>

int main() {
	pid_t pid;

	printf("Original process PID : %d\n", getpid());

	for (int i = 0; i < 4; i++) {
		pid = fork();

		if (pid < 0) {
			fprintf(stderr, "Fork failed.\n");
		} else if (pid == 0) {
			printf("Child PID: %d\n", getpid());
		}
	}

	return 0;
}
