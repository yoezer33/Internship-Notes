#include <stdio.h>
#include <stdlib.h>

int main(void) {
    /* Bug A */
    int *scores = malloc(5 * sizeof(int));
    for (int i = 0; i <= 5; i++)
        scores[i] = i * 10;
    printf("last score: %d\n", scores[4]);
    free(scores);

    /* Bug B */
    int *temp = malloc(sizeof(int));
    *temp = 42;
    free(temp);
    printf("temp after free: %d\n", *temp);

    return 0;
}