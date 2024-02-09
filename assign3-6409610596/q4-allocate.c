#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // a.
    // allocate 50 bytes memory
    char *ptr_a = malloc(50);
    memset(ptr_a, 'a', 50);

    // b.
    // allocate 50 bytes memory
    char *ptr_b = calloc(50, sizeof(char));
    // check each byte is 0
    int count = 0;
    for (int i = 0; i < 50; i++) {
        if (ptr_b[i] != 0) {
            fprintf(stderr, "calloc() did not initialize memory to 0.\n");
            count++;
            return 1;
        }
    }
    if (count == 0) {
        printf("Every bytes allocated by calloc() are initialize to 0\n");
    }

    // c.
    // expand the space
    char *nptr = realloc(ptr_a, 75);
    printf("Original ptr_a value: %p\n", (void *)ptr_a);
    printf("New nptr value after realloc: %p\n", (void *)nptr);

    // Free allocated memory
    free(ptr_b);
    free(nptr);

    return 0;
}

