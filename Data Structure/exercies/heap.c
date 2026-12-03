/*
 * 04_heap.c - IDE202 DSA evidence: binary min-heap and priority queue
 * Array-based heap: parent of i is (i-1)/2, children are 2i+1 and 2i+2.
 *
 * Compile: gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined 04_heap.c -o 04_heap
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "test_util.h"

typedef struct {
    int priority;            /* smaller number = more urgent */
    const char *label;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} MinHeap;

void heap_init(MinHeap *h) {
    h->capacity = 2;
    h->size = 0;
    h->items = malloc(h->capacity * sizeof(Item));
    if (!h->items) { perror("malloc"); exit(1); }
}

static void swap_items(Item *a, Item *b) { Item t = *a; *a = *b; *b = t; }

static void sift_up(MinHeap *h, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h->items[parent].priority <= h->items[i].priority) break;
        swap_items(&h->items[parent], &h->items[i]);
        i = parent;
    }
}

static void sift_down(MinHeap *h, int i) {
    for (;;) {
        int l = 2 * i + 1, r = l + 1, smallest = i;
        if (l < h->size && h->items[l].priority < h->items[smallest].priority) smallest = l;
        if (r < h->size && h->items[r].priority < h->items[smallest].priority) smallest = r;
        if (smallest == i) break;
        swap_items(&h->items[i], &h->items[smallest]);
        i = smallest;
    }
}

/* O(log n); the array doubles when full (amortised O(1) for the growth) */
void heap_push(MinHeap *h, int priority, const char *label) {
    if (h->size == h->capacity) {
        h->capacity *= 2;
        Item *bigger = realloc(h->items, h->capacity * sizeof(Item));
        if (!bigger) { perror("realloc"); exit(1); }
        h->items = bigger;
    }
    h->items[h->size].priority = priority;
    h->items[h->size].label = label;
    sift_up(h, h->size);
    h->size++;
}

/* O(log n). Returns 0 if the heap is empty */
int heap_pop(MinHeap *h, Item *out) {
    if (h->size == 0) return 0;
    *out = h->items[0];
    h->items[0] = h->items[--h->size];
    sift_down(h, 0);
    return 1;
}

/* O(1) */
int heap_peek(const MinHeap *h, Item *out) {
    if (h->size == 0) return 0;
    *out = h->items[0];
    return 1;
}

void heap_free(MinHeap *h) { free(h->items); h->items = NULL; h->size = h->capacity = 0; }

/* verifies the heap property for every parent/child pair, O(n) */
static int is_min_heap(const MinHeap *h) {
    for (int i = 1; i < h->size; i++)
        if (h->items[(i - 1) / 2].priority > h->items[i].priority) return 0;
    return 1;
}

/* O(n log n): push everything, pop everything */
void heap_sort_ints(int a[], int n) {
    MinHeap h;
    heap_init(&h);
    for (int i = 0; i < n; i++) heap_push(&h, a[i], NULL);
    for (int i = 0; i < n; i++) { Item it; heap_pop(&h, &it); a[i] = it.priority; }
    heap_free(&h);
}

/* ---------- tests ---------- */
static void test_heap(void) {
    printf("\n== Min-heap ==\n");
    MinHeap h;
    heap_init(&h);
    Item it;
    CHECK("pop on empty heap returns 0", heap_pop(&h, &it) == 0);
    CHECK("peek on empty heap returns 0", heap_peek(&h, &it) == 0);

    int input[] = {5, 3, 8, 1, 9, 2};
    for (int i = 0; i < 6; i++) heap_push(&h, input[i], NULL);
    CHECK("heap property holds after 6 pushes", is_min_heap(&h));
    CHECK("peek returns the smallest (1) without removing it", heap_peek(&h, &it) && it.priority == 1 && h.size == 6);

    int expect[] = {1, 2, 3, 5, 8, 9}, ok = 1;
    for (int i = 0; i < 6; i++) {
        if (!heap_pop(&h, &it) || it.priority != expect[i]) ok = 0;
        if (!is_min_heap(&h)) ok = 0;
    }
    CHECK("pops come out in ascending order and heap property holds throughout", ok);
    CHECK("heap is empty again", h.size == 0);

    for (int i = 100; i >= 1; i--) heap_push(&h, i, NULL);   /* worst case input order */
    CHECK("capacity grew past the initial 2", h.capacity >= 100);
    ok = 1;
    for (int i = 1; i <= 100; i++) if (!heap_pop(&h, &it) || it.priority != i) ok = 0;
    CHECK("100 descending pushes come out ascending", ok);

    int dups[] = {4, 4, 2, 2, 7, 4};
    for (int i = 0; i < 6; i++) heap_push(&h, dups[i], NULL);
    int dexpect[] = {2, 2, 4, 4, 4, 7}; ok = 1;
    for (int i = 0; i < 6; i++) if (!heap_pop(&h, &it) || it.priority != dexpect[i]) ok = 0;
    CHECK("duplicate priorities handled correctly", ok);
    heap_free(&h);
}

static void test_heap_sort(void) {
    printf("\n== Heap sort ==\n");
    int a[] = {29, -3, 15, 0, 15, 8, 100, -50, 42};
    int expect[] = {-50, -3, 0, 8, 15, 15, 29, 42, 100};
    heap_sort_ints(a, 9);
    int ok = 1;
    for (int i = 0; i < 9; i++) if (a[i] != expect[i]) ok = 0;
    CHECK("heap_sort_ints sorts a mixed array with duplicates and negatives", ok);

    int one[] = {7};
    heap_sort_ints(one, 1);
    CHECK("heap_sort_ints handles a single element", one[0] == 7);
}

static void test_priority_queue(void) {
    printf("\n== Application: task priority queue ==\n");
    MinHeap q;
    heap_init(&q);
    heap_push(&q, 4, "Reply to email");
    heap_push(&q, 2, "Fix login bug");
    heap_push(&q, 5, "Write report");
    heap_push(&q, 1, "Prepare demo");
    Item it;
    const char *expected[] = {"Prepare demo", "Fix login bug", "Reply to email", "Write report"};
    int ok = 1;
    for (int i = 0; i < 4; i++) {
        heap_pop(&q, &it);
        printf("  %d. [priority %d] %s\n", i + 1, it.priority, it.label);
        if (it.label != expected[i] && strcmp(it.label, expected[i]) != 0) ok = 0;
    }
    CHECK("tasks are served most urgent first", ok);
    heap_free(&q);
}

int main(void) {
    printf("IDE202 Heap / Priority Queue Evidence\n");
    test_heap();
    test_heap_sort();
    test_priority_queue();
    return test_summary();
}