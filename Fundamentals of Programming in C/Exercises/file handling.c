#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

typedef struct {
    char name[20];
    int marks;
} Student;


int save_text(const char *path, const Student *list, int n) {
    FILE *fp = fopen(path, "w");
    if (fp == NULL) { perror("fopen (write)"); return -1; }
    for (int i = 0; i < n; i++)
        fprintf(fp, "%s,%d\n", list[i].name, list[i].marks);
    fclose(fp);
    return 0;
}


int append_text(const char *path, const Student *s) {
    FILE *fp = fopen(path, "a");
    if (fp == NULL) { perror("fopen (append)"); return -1; }
    fprintf(fp, "%s,%d\n", s->name, s->marks);
    fclose(fp);
    return 0;
}


int load_text(const char *path, Student *list, int max) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) { perror("fopen (read)"); return -1; }
    char line[64];
    int n = 0;
    while (n < max && fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%19[^,],%d", list[n].name, &list[n].marks) == 2)
            n++;
    }
    fclose(fp);
    return n;
}


int save_binary(const char *path, const Student *list, int n) {
    FILE *fp = fopen(path, "wb");
    if (fp == NULL) { perror("fopen (wb)"); return -1; }
    size_t written = fwrite(list, sizeof(Student), n, fp);
    fclose(fp);
    return (written == (size_t)n) ? 0 : -1;
}

int load_binary(const char *path, Student *list, int max) {
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) { perror("fopen (rb)"); return -1; }
    size_t got = fread(list, sizeof(Student), max, fp);
    fclose(fp);
    return (int)got;
}

static void print_all(const Student *list, int n) {
    double total = 0;
    for (int i = 0; i < n; i++) {
        printf("  %-6s %d\n", list[i].name, list[i].marks);
        total += list[i].marks;
    }
    if (n > 0) printf("  average: %.2f\n", total / n);
}

int main(void) {
    Student original[] = {{"Pema", 78}, {"Tashi", 85}, {"Dorji", 91}};
    Student loaded[MAX];
    int n;

    printf("1. Save and load as text (students.csv)\n");
    save_text("students.csv", original, 3);
    Student extra = {"Yangzom", 88};
    append_text("students.csv", &extra);
    n = load_text("students.csv", loaded, MAX);
    printf("  read %d records\n", n);
    print_all(loaded, n);

    printf("\n2. Save and load as binary (students.bin)\n");
    save_binary("students.bin", loaded, n);
    Student from_bin[MAX];
    int m = load_binary("students.bin", from_bin, MAX);
    printf("  read %d records, identical to text copy: %s\n", m,
           (m == n && memcmp(loaded, from_bin, n * sizeof(Student)) == 0) ? "yes" : "no");

    printf("\n3. Error handling: opening a file that does not exist\n");
    fflush(stdout);   /* so this line appears before perror's message on stderr */
    int r = load_text("no_such_file.csv", loaded, MAX);
    printf("  load_text returned %d (handled without crashing)\n", r);

    remove("students.csv");
    remove("students.bin");
    return 0;
}