#include <stdio.h>
#include <stdlib.h>

int global = 10;

int main(void) {
    int local = 20;
    int *heap = malloc(sizeof(int));

    printf("Code:  %p\n", (void *)main);
    printf("Data:  %p\n", (void *)&global);
    printf("Stack: %p\n", (void *)&local);
    printf("Heap:  %p\n\n", (void *)heap);

    free(heap);
}

