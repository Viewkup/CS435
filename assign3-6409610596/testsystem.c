#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

	// if no command line argument print usage of testsysystem command
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <shell_command>\n", argv[0]);
		return 1;
	}

	// store command line argument in variable command
	char *command = argv[1];

	// run command from command line arguments
	int status = system(command);

	return 0;
}
