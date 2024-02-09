#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>

int system(const char *cmdstring) { /* version with out signal handling */
	pid_t pid;
	int status;

	if (cmdstring == NULL)
		return(1);

	if ((pid = fork()) < 0) {
		status = -1;
	} else if (pid == 0) { /* child */
		execl("/bin/sh", "sh", "-c", cmdstring, (char *)0);
		_exit(127); /* execl error */
	} else { /* parent */
		while (waitpid(pid, &status, 0) < 0) {
			if (errno != EINTR) {
				status = -1; /* error toher than EINTK from waitpid() */
				break;
			}
		}
	}
}

void err_sys(char message[]) {
	// print error message to stderr
	perror(message);
}

void pr_exit(int status) {
        if (WIFEXITED(status))
		// normal exit
                printf("normal termination, exit status = %d\n",
                                WEXITSTATUS(status));
        else if (WIFSIGNALED(status))
		// abnormal exit
                printf("abnormal termination, signal number = %d%s\n",
                                WTERMSIG(status),
#ifdef  WCOREDUMP
                                WCOREDUMP(status) ? " (core file generated)" : "");
#else
                                "");
#endif
        else if (WIFSTOPPED(status))
                printf("child stopped, signal number = %d\n",
                                WSTOPSIG(status));
}

int main(void) {
	int status;

	// run date command
	if ((status = system("date")) < 0)
		err_sys("system() error");

	pr_exit(status);

	if ((status = system("nosuchcommand")) < 0)
		err_sys("system() error");

	pr_exit(status);

	if ((status = system("who; exit 44")) < 0)
		err_sys("system() error");

	pr_exit(status);

	exit(0);
}
