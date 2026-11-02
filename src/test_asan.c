#include <stdlib.h>
#include <stdio.h>

int main(void) {
    int *ptr = malloc(sizeof(int));

    free(ptr);

    printf("%d\n", ptr[0]);

    return 0;
}