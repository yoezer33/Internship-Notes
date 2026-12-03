/*
 * 02_sorting.c - IDE202 DSA evidence: sorting algorithms + measured complexity
 * Implements bubble, selection, insertion, merge and quick sort. Every comparison
 * goes through less(), which counts it, so the program can MEASURE how the work
 * grows with n and compare the result with the theory.
 *
 * Compile: gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined 02_sorting.c -o 02_sorting
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "test_util.h"

static long cmp_count;
static int less(int a, int b) { cmp_count++; return a < b; }
static void swap_int(int *a, int *b) { int t = *a; *a = *b; *b = t; }

/* Bubble sort: O(n^2) worst/average, O(n) best (already sorted, thanks to early exit). Stable. */
void bubble_sort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++)
            if (less(a[j + 1], a[j])) { swap_int(&a[j], &a[j + 1]); swapped = 1; }
        if (!swapped) break;
    }
}

/* Selection sort: always n(n-1)/2 comparisons, O(n^2) in every case. Not stable. */
void selection_sort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (less(a[j], a[min])) min = j;
        if (min != i) swap_int(&a[i], &a[min]);
    }
}

/* Insertion sort: O(n^2) worst/average, O(n) best. Stable. Good for small/nearly sorted data. */
void insertion_sort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && less(key, a[j])) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

/* Merge sort: O(n log n) in every case, O(n) extra space. Stable. */
static void merge_rec(int a[], int tmp[], int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    merge_rec(a, tmp, lo, mid);
    merge_rec(a, tmp, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        tmp[k++] = less(a[j], a[i]) ? a[j++] : a[i++];
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
}
void merge_sort(int a[], int n) {
    if (n < 2) return;
    int *tmp = malloc(n * sizeof(int));
    if (!tmp) { perror("malloc"); exit(1); }
    merge_rec(a, tmp, 0, n - 1);
    free(tmp);
}

/* Quick sort (Lomuto partition, last element as pivot):
 * O(n log n) average, O(n^2) worst case - which happens on already sorted input with this pivot rule. */
static int partition(int a[], int lo, int hi) {
    int pivot = a[hi], i = lo - 1;
    for (int j = lo; j < hi; j++)
        if (less(a[j], pivot)) swap_int(&a[++i], &a[j]);
    swap_int(&a[i + 1], &a[hi]);
    return i + 1;
}
static void quick_rec(int a[], int lo, int hi) {
    if (lo < hi) {
        int p = partition(a, lo, hi);
        quick_rec(a, lo, p - 1);
        quick_rec(a, p + 1, hi);
    }
}
void quick_sort(int a[], int n) { quick_rec(a, 0, n - 1); }

/* ---------- testing helpers ---------- */
typedef void (*SortFn)(int[], int);
typedef struct { const char *name; SortFn fn; } Algo;
static const Algo ALGOS[] = {
    {"bubble", bubble_sort}, {"selection", selection_sort}, {"insertion", insertion_sort},
    {"merge", merge_sort},   {"quick", quick_sort}
};
#define NALGOS 5

static int cmp_int(const void *x, const void *y) {
    int a = *(const int *)x, b = *(const int *)y;
    return (a > b) - (a < b);
}

/* sort a copy with f and compare against the C library's qsort as the reference */
static int sorts_correctly(SortFn f, const int in[], int n) {
    int *mine = malloc((n > 0 ? n : 1) * sizeof(int));
    int *ref  = malloc((n > 0 ? n : 1) * sizeof(int));
    if (!mine || !ref) { perror("malloc"); exit(1); }
    memcpy(mine, in, n * sizeof(int));
    memcpy(ref,  in, n * sizeof(int));
    f(mine, n);
    qsort(ref, n, sizeof(int), cmp_int);
    int ok = (memcmp(mine, ref, n * sizeof(int)) == 0);
    free(mine); free(ref);
    return ok;
}

static void fill_random(int a[], int n, unsigned seed) {
    srand(seed);
    for (int i = 0; i < n; i++) a[i] = rand() % 100000;
}
static void fill_sorted(int a[], int n) { for (int i = 0; i < n; i++) a[i] = i; }

static long count_comparisons(SortFn f, const int in[], int n) {
    int *c = malloc(n * sizeof(int));
    if (!c) { perror("malloc"); exit(1); }
    memcpy(c, in, n * sizeof(int));
    cmp_count = 0;
    f(c, n);
    long r = cmp_count;
    free(c);
    return r;
}

static void test_correctness(void) {
    printf("\n== Correctness against qsort (7 input shapes x 5 algorithms) ==\n");
    int empty[1] = {0};
    int single[] = {42};
    int dups[] = {5, 5, 5, 5, 5, 5};
    int reversed[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int negatives[] = {3, -1, -7, 0, 12, -3, 5};
    int random50[50];
    fill_random(random50, 50, 7);

    struct { const char *label; const int *data; int n; } cases[] = {
        {"empty array", empty, 0}, {"single element", single, 1}, {"all duplicates", dups, 6},
        {"reverse order", reversed, 10}, {"already sorted", sorted, 10},
        {"negative numbers", negatives, 7}, {"50 random values", random50, 50}
    };
    for (int a = 0; a < NALGOS; a++) {
        for (int c = 0; c < 7; c++) {
            char desc[96];
            snprintf(desc, sizeof desc, "%s sort: %s", ALGOS[a].name, cases[c].label);
            CHECK(desc, sorts_correctly(ALGOS[a].fn, cases[c].data, cases[c].n));
        }
    }
}

static void test_complexity_claims(void) {
    printf("\n== Complexity claims checked by counting comparisons (n = 1000) ==\n");
    enum { N = 1000 };
    static int sorted[N], random_data[N];
    fill_sorted(sorted, N);
    fill_random(random_data, N, 42);

    CHECK("selection sort does exactly n(n-1)/2 = 499500 comparisons",
          count_comparisons(selection_sort, random_data, N) == (long)N * (N - 1) / 2);
    CHECK("insertion sort on sorted input does n-1 = 999 comparisons (best case O(n))",
          count_comparisons(insertion_sort, sorted, N) == N - 1);
    CHECK("bubble sort on sorted input does n-1 = 999 comparisons (early exit)",
          count_comparisons(bubble_sort, sorted, N) == N - 1);
    CHECK("quick sort on sorted input does n(n-1)/2 comparisons (worst case O(n^2))",
          count_comparisons(quick_sort, sorted, N) == (long)N * (N - 1) / 2);
    CHECK("merge sort on random input stays under n*ceil(log2 n) = 10000 comparisons",
          count_comparisons(merge_sort, random_data, N) < 10000);
    CHECK("quick sort on random input is far below n^2/2 (under 15000)",
          count_comparisons(quick_sort, random_data, N) < 15000);
}

static void benchmark(void) {
    const int sizes[] = {500, 1000, 2000, 4000};
    printf("\n== Measured comparisons on random data (seed 42) ==\n");
    printf("%-10s %10s %10s %10s %10s   %s\n", "algorithm", "n=500", "n=1000", "n=2000", "n=4000", "growth when n doubles (2000->4000)");
    for (int a = 0; a < NALGOS; a++) {
        long c[4];
        for (int s = 0; s < 4; s++) {
            int *data = malloc(sizes[s] * sizeof(int));
            if (!data) { perror("malloc"); exit(1); }
            fill_random(data, sizes[s], 42);
            c[s] = count_comparisons(ALGOS[a].fn, data, sizes[s]);
            free(data);
        }
        printf("%-10s %10ld %10ld %10ld %10ld   x%.2f\n", ALGOS[a].name, c[0], c[1], c[2], c[3], (double)c[3] / c[2]);
    }
    printf("(about x4 means O(n^2); a little over x2 means O(n log n))\n");

    printf("\n== Measured comparisons on already-sorted input, n = 2000 ==\n");
    int *sorted = malloc(2000 * sizeof(int));
    if (!sorted) { perror("malloc"); exit(1); }
    fill_sorted(sorted, 2000);
    for (int a = 0; a < NALGOS; a++)
        printf("%-10s %10ld\n", ALGOS[a].name, count_comparisons(ALGOS[a].fn, sorted, 2000));
    free(sorted);
}

int main(void) {
    printf("IDE202 Sorting Algorithms Evidence\n");
    test_correctness();
    test_complexity_claims();
    benchmark();
    return test_summary();
}