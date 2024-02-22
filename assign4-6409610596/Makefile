CC = gcc
CFLAGS = -Wall -Wextra -Werror

# List of source files
SRCS = q1-pipe.c q2-pipe.c q3-pipe.c q4-pipe.c q5-pipe.c q7-pipe.c q8-pipe.c

# List of executable files (replace .c extension with empty string)
EXECS = $(SRCS:.c=)

all: $(EXECS)

# Rule to build each executable
%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(EXECS)
