/*
 * 01_pointers.c - IDE202 C evidence: pointers and pointer arithmetic
 * Compile: gcc -Wall -Wextra -std=c11 -g 01_pointers.c -o 01_pointers
 */
#include <stdio.h>

/* swap two ints through their addresses */
void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/* string length using a pointer instead of an index */
int my_strlen(const char *s) {
    const char *p = s;
    while (*p != '\0') p++;
    return (int)(p - s);          /* pointer subtraction gives element count */
}

/* sum an array by walking a pointer */
int sum_with_pointer(const int *arr, int n) {
    int total = 0;
    for (const int *p = arr; p < arr + n; p++)
        total += *p;
    return total;
}

/* reverse an array in place with two pointers moving towards each other */
void reverse_in_place(int *arr, int n) {
    int *left = arr, *right = arr + n - 1;
    while (left < right) {
        swap(left, right);
        left++;
        right--;
    }
}

/* a function that returns two results through pointers */
void min_max(const int *arr, int n, int *min_out, int *max_out) {
    *min_out = *max_out = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < *min_out) *min_out = arr[i];
        if (arr[i] > *max_out) *max_out = arr[i];
    }
}

int main(void) {
    int x = 5, y = 9;
    printf("Before swap: x=%d y=%d\n", x, y);
    swap(&x, &y);
    printf("After swap:  x=%d y=%d\n\n", x, y);

    int data[] = {4, 8, 15, 16, 23, 42};
    int n = (int)(sizeof(data) / sizeof(data[0]));

    /* arr[i] and *(arr + i) are the same thing; pointers move in units of the type size */
    printf("Address and value of each element (int is %zu bytes):\n", sizeof(int));
    for (int i = 0; i < n; i++)
        printf("  data[%d] at %p = %d   (*(data+%d) = %d)\n",
               i, (void *)&data[i], data[i], i, *(data + i));

    printf("\nSum via pointer walk: %d\n", sum_with_pointer(data, n));

    int lo, hi;
    min_max(data, n, &lo, &hi);
    printf("Min=%d Max=%d (returned through pointers)\n", lo, hi);

    reverse_in_place(data, n);
    printf("Reversed: ");
    for (int i = 0; i < n; i++) printf("%d ", data[i]);
    printf("\n");

    const char *word = "pointer";
    printf("\nmy_strlen(\"%s\") = %d\n", word, my_strlen(word));

    /* pointer to pointer */
    int value = 7;
    int *p = &value;
    int **pp = &p;
    **pp = 99;
    printf("Changed value through pointer-to-pointer: value=%d\n", value);

    return 0;
}