#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 100
#define INITIAL_NUM_LINES 5
#define LINE_SIZE_INCREMENT 10
#define MAX_NUM_LINES 20

typedef struct strline {
    char *line;
    int strsize;
    int linesize;
} strline;

// Function for resize strline space
void resize_strline_array(strline **lines, int *num_lines, int new_size) {
    *lines = (strline *)realloc(*lines, new_size * sizeof(strline));
    if (*lines == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(1);
    }
    *num_lines = new_size;
}

int main() {
    // Allocate memory for strline array
    strline *lines = (strline *)calloc(INITIAL_NUM_LINES, sizeof(strline));
    if (lines == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    int num_lines = INITIAL_NUM_LINES;

    // Read data from stdin
    char buffer[BUFFER_SIZE];
    int current_line = 0;
    while (fgets(buffer, BUFFER_SIZE, stdin) != NULL) {
        // Check if we need to resize the strline array
        if (current_line >= num_lines) {
            resize_strline_array(&lines, &num_lines, num_lines + LINE_SIZE_INCREMENT);
        }

        // Allocate memory for line in current strline element
        lines[current_line].line = (char *)malloc(LINE_SIZE_INCREMENT);
        if (lines[current_line].line == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }
        lines[current_line].linesize = LINE_SIZE_INCREMENT;
        lines[current_line].strsize = 0;

        // Copy data from buffer to line
        int buffer_len = strlen(buffer);
        if (buffer_len <= LINE_SIZE_INCREMENT) {
            strncpy(lines[current_line].line, buffer, LINE_SIZE_INCREMENT);
            lines[current_line].strsize = buffer_len;
        } else {
            // Calculate new linesize divisible by 10
            int new_linesize = ((buffer_len + LINE_SIZE_INCREMENT - 1) / LINE_SIZE_INCREMENT) * LINE_SIZE_INCREMENT;
            lines[current_line].line = (char *)realloc(lines[current_line].line, new_linesize);
            if (lines[current_line].line == NULL) {
                fprintf(stderr, "Memory reallocation failed\n");
                return 1;
            }
            strncpy(lines[current_line].line, buffer, new_linesize);
            lines[current_line].strsize = buffer_len;
            lines[current_line].linesize = new_linesize;
        }

        current_line++;

        // Check if number of lines exceeds maximum limit
        if (current_line >= MAX_NUM_LINES)
            break;
    }

    // Print every line to stdout
    printf("========== Result ==========\n");
    for (int i = 0; i < current_line; i++) {
        printf("%s", lines[i].line);
    }

    // Free allocated memory
    for (int i = 0; i < current_line; i++) {
        free(lines[i].line);
    }
    free(lines);

    return 0;
}
