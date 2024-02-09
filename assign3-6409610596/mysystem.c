#include <stdio.h>
#include <stdlib.h>

// function to delete commandstr.txt file
void scrapper() {
    system("rm -f commandstr.txt");
}

int main(int argc, char *argv[]) {
    // check if command line arguments are correct
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s <commandstr> [<exitcode>]\n", argv[0]);
        return 1;
    }

    // store command line argument in variable commandstr
    char *commandstr = argv[1];

    // run commandstr from command line arguments
    int status = system(commandstr);

    // write commandstr to commandstr.txt
    char write_command[100];
    snprintf(write_command, sizeof(write_command), "echo '%s' > commandstr.txt", commandstr);
    system(write_command);

    // check if exit code is provided
    if (argc == 3) {
        int exitcode = atoi(argv[2]);
        if (exitcode == 0) {
            // exiting without scrapper
            exit(exitcode);
        } else if (exitcode == 1) {
            // exiting with scrapper
            atexit(scrapper);
            exit(exitcode);
        } else {
            fprintf(stderr, "Invalid exit code\n");
            return 1;
        }
    } else {
        // exiting with scrapper
        atexit(scrapper);
        exit(0);
    }

    return 0;
}

