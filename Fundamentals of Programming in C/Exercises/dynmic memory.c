#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    int marks;
} Student;


char *my_strdup(const char *s) {
    size_t len = strlen(s);
    char *copy = malloc(len + 1);          
    if (copy == NULL) return NULL;
    memcpy(copy, s, len + 1);
    return copy;
}

int main(void) {
   
    int n = 5;
    int *squares = malloc(n * sizeof(int));
    if (squares == NULL) { fprintf(stderr, "malloc failed\n"); return 1; }
    for (int i = 0; i < n; i++) squares[i] = (i + 1) * (i + 1);
    printf("malloc array: ");
    for (int i = 0; i < n; i++) printf("%d ", squares[i]);
    printf("\n");

    
    int *bigger = realloc(squares, 8 * sizeof(int));
    if (bigger == NULL) { free(squares); return 1; }   /* old block still valid if realloc fails */
    squares = bigger;
    for (int i = n; i < 8; i++) squares[i] = (i + 1) * (i + 1);
    printf("after realloc: ");
    for (int i = 0; i < 8; i++) printf("%d ", squares[i]);
    printf("\n");
    free(squares);
    squares = NULL;                       

    
    int *zeros = calloc(6, sizeof(int));
    if (zeros == NULL) return 1;
    int all_zero = 1;
    for (int i = 0; i < 6; i++) if (zeros[i] != 0) all_zero = 0;
    printf("calloc memory all zero: %s\n", all_zero ? "yes" : "no");
    free(zeros);

   
    char *copy = my_strdup("heap string");
    if (copy == NULL) return 1;
    copy[0] = 'H';
    printf("heap string copy: %s (length %zu)\n", copy, strlen(copy));
    free(copy);


    int count = 3;
    Student *class_list = malloc(count * sizeof(Student));
    if (class_list == NULL) return 1;
    const char *names[] = {"Pema", "Tashi", "Dorji"};
    int marks[] = {78, 85, 91};
    for (int i = 0; i < count; i++) {
        strncpy(class_list[i].name, names[i], sizeof(class_list[i].name) - 1);
        class_list[i].name[sizeof(class_list[i].name) - 1] = '\0';
        class_list[i].marks = marks[i];
    }
    double total = 0;
    for (int i = 0; i < count; i++) {
        printf("  %-6s %d\n", class_list[i].name, class_list[i].marks);
        total += class_list[i].marks;
    }
    printf("average mark: %.2f\n", total / count);
    free(class_list);

    printf("All allocations freed.\n");
    return 0;
}