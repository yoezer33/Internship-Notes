/*
 * ds_evidence.c
 * IDE202 Semester Internship - Data Structures and Algorithms in C
 *
 * Implements: singly linked list, dynamic stack, circular queue,
 *             binary search tree, linear search, binary search.
 * Each structure has test cases at the bottom (see run_tests()).
 * Time complexity is noted above every operation.
 *
 * Compile:  gcc -Wall -Wextra -std=c11 -g ds_evidence.c -o ds_evidence
 * Run:      ./ds_evidence
 * Memory:   valgrind --leak-check=full ./ds_evidence   (if valgrind installed)
 */

#include <stdio.h>
#include <stdlib.h>

/* ---------- tiny test harness ---------- */
static int tests_run = 0, tests_passed = 0;

#define CHECK(desc, cond)                                         \
    do {                                                          \
        tests_run++;                                              \
        if (cond) { tests_passed++; printf("  [PASS] %s\n", desc); } \
        else      { printf("  [FAIL] %s  (line %d)\n", desc, __LINE__); } \
    } while (0)

/* =====================================================
 * 1. SINGLY LINKED LIST
 * ===================================================== */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* O(1) */
Node *list_insert_head(Node *head, int value) {
    Node *n = malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(1); }
    n->data = value;
    n->next = head;
    return n;
}

/* O(n) - must walk to the end */
Node *list_insert_tail(Node *head, int value) {
    Node *n = malloc(sizeof(Node));
    if (!n) { perror("malloc"); exit(1); }
    n->data = value;
    n->next = NULL;
    if (head == NULL) return n;
    Node *cur = head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = n;
    return head;
}

/* O(n) */
Node *list_delete(Node *head, int value) {
    Node *prev = NULL, *cur = head;
    while (cur != NULL && cur->data != value) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return head;          /* not found */
    if (prev == NULL) head = cur->next;    /* deleting the head */
    else prev->next = cur->next;
    free(cur);
    return head;
}

/* O(n) */
Node *list_search(Node *head, int value) {
    for (Node *cur = head; cur != NULL; cur = cur->next)
        if (cur->data == value) return cur;
    return NULL;
}

/* O(n) */
int list_length(Node *head) {
    int count = 0;
    for (Node *cur = head; cur != NULL; cur = cur->next) count++;
    return count;
}

/* O(n) - writes values into out[]; returns how many were written */
int list_to_array(Node *head, int out[], int max) {
    int i = 0;
    for (Node *cur = head; cur != NULL && i < max; cur = cur->next)
        out[i++] = cur->data;
    return i;
}

/* O(n) */
void list_free(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

/* =====================================================
 * 2. STACK (dynamic array that grows with realloc)
 * ===================================================== */
typedef struct {
    int *items;
    int top;        /* number of elements */
    int capacity;
} Stack;

void stack_init(Stack *s) {
    s->capacity = 2;
    s->top = 0;
    s->items = malloc(s->capacity * sizeof(int));
    if (!s->items) { perror("malloc"); exit(1); }
}

/* O(1) amortised - occasional O(n) when the array doubles */
void stack_push(Stack *s, int value) {
    if (s->top == s->capacity) {
        s->capacity *= 2;
        int *bigger = realloc(s->items, s->capacity * sizeof(int));
        if (!bigger) { perror("realloc"); exit(1); }
        s->items = bigger;
    }
    s->items[s->top++] = value;
}

/* O(1). Returns 1 on success, 0 if the stack is empty */
int stack_pop(Stack *s, int *out) {
    if (s->top == 0) return 0;
    *out = s->items[--s->top];
    return 1;
}

/* O(1) */
int stack_peek(const Stack *s, int *out) {
    if (s->top == 0) return 0;
    *out = s->items[s->top - 1];
    return 1;
}

int stack_empty(const Stack *s) { return s->top == 0; }

void stack_free(Stack *s) {
    free(s->items);
    s->items = NULL;
    s->top = s->capacity = 0;
}

/* =====================================================
 * 3. CIRCULAR QUEUE (fixed capacity)
 * ===================================================== */
#define QUEUE_CAP 5

typedef struct {
    int items[QUEUE_CAP];
    int front;   /* index of next element to remove */
    int size;
} Queue;

void queue_init(Queue *q) { q->front = 0; q->size = 0; }

/* O(1). Returns 0 if full */
int queue_enqueue(Queue *q, int value) {
    if (q->size == QUEUE_CAP) return 0;
    int rear = (q->front + q->size) % QUEUE_CAP;
    q->items[rear] = value;
    q->size++;
    return 1;
}

/* O(1). Returns 0 if empty */
int queue_dequeue(Queue *q, int *out) {
    if (q->size == 0) return 0;
    *out = q->items[q->front];
    q->front = (q->front + 1) % QUEUE_CAP;
    q->size--;
    return 1;
}

/* =====================================================
 * 4. BINARY SEARCH TREE
 * ===================================================== */
typedef struct TreeNode {
    int key;
    struct TreeNode *left, *right;
} TreeNode;

static TreeNode *tree_new_node(int key) {
    TreeNode *n = malloc(sizeof(TreeNode));
    if (!n) { perror("malloc"); exit(1); }
    n->key = key;
    n->left = n->right = NULL;
    return n;
}

/* O(h): O(log n) balanced, O(n) worst case (sorted input) */
TreeNode *bst_insert(TreeNode *root, int key) {
    if (root == NULL) return tree_new_node(key);
    if (key < root->key) root->left = bst_insert(root->left, key);
    else if (key > root->key) root->right = bst_insert(root->right, key);
    /* duplicates are ignored */
    return root;
}

/* O(h) */
TreeNode *bst_search(TreeNode *root, int key) {
    while (root != NULL && root->key != key)
        root = (key < root->key) ? root->left : root->right;
    return root;
}

static TreeNode *bst_min(TreeNode *root) {
    while (root->left != NULL) root = root->left;
    return root;
}

/* O(h) - three cases: leaf, one child, two children */
TreeNode *bst_delete(TreeNode *root, int key) {
    if (root == NULL) return NULL;
    if (key < root->key) root->left = bst_delete(root->left, key);
    else if (key > root->key) root->right = bst_delete(root->right, key);
    else {
        if (root->left == NULL) {
            TreeNode *r = root->right;
            free(root);
            return r;
        }
        if (root->right == NULL) {
            TreeNode *l = root->left;
            free(root);
            return l;
        }
        TreeNode *succ = bst_min(root->right);   /* in-order successor */
        root->key = succ->key;
        root->right = bst_delete(root->right, succ->key);
    }
    return root;
}

/* O(n) - visits every node; inorder gives sorted output */
void bst_inorder(const TreeNode *root, int out[], int *idx) {
    if (root == NULL) return;
    bst_inorder(root->left, out, idx);
    out[(*idx)++] = root->key;
    bst_inorder(root->right, out, idx);
}

/* O(n) */
int bst_height(const TreeNode *root) {
    if (root == NULL) return 0;
    int l = bst_height(root->left), r = bst_height(root->right);
    return 1 + (l > r ? l : r);
}

/* O(n) */
void bst_free(TreeNode *root) {
    if (root == NULL) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}

/* =====================================================
 * 5. SEARCHING
 * ===================================================== */

/* O(n) - works on unsorted data. Returns index or -1 */
int linear_search(const int a[], int n, int target) {
    for (int i = 0; i < n; i++)
        if (a[i] == target) return i;
    return -1;
}

/* O(log n) - array MUST be sorted ascending. Returns index or -1 */
int binary_search(const int a[], int n, int target) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

/* =====================================================
 * TEST CASES
 * ===================================================== */
static int arrays_equal(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++) if (a[i] != b[i]) return 0;
    return 1;
}

static void test_linked_list(void) {
    printf("\n== Singly linked list ==\n");
    Node *head = NULL;
    int buf[10], n;

    CHECK("empty list has length 0", list_length(head) == 0);

    head = list_insert_head(head, 20);
    head = list_insert_head(head, 10);        /* 10 -> 20 */
    head = list_insert_tail(head, 30);        /* 10 -> 20 -> 30 */
    n = list_to_array(head, buf, 10);
    int expect1[] = {10, 20, 30};
    CHECK("insert head/tail gives 10,20,30", n == 3 && arrays_equal(buf, expect1, 3));

    CHECK("search finds 20", list_search(head, 20) != NULL);
    CHECK("search misses 99", list_search(head, 99) == NULL);

    head = list_delete(head, 20);             /* middle */
    n = list_to_array(head, buf, 10);
    int expect2[] = {10, 30};
    CHECK("delete middle node leaves 10,30", n == 2 && arrays_equal(buf, expect2, 2));

    head = list_delete(head, 10);             /* head */
    CHECK("delete head leaves length 1", list_length(head) == 1 && head->data == 30);

    head = list_delete(head, 99);             /* absent */
    CHECK("delete absent value changes nothing", list_length(head) == 1);

    head = list_delete(head, 30);             /* last remaining */
    CHECK("deleting last node gives empty list", head == NULL);

    list_free(head);
}

static void test_stack(void) {
    printf("\n== Stack (LIFO) ==\n");
    Stack s;
    stack_init(&s);
    int v;

    CHECK("new stack is empty", stack_empty(&s));
    CHECK("pop on empty returns 0", stack_pop(&s, &v) == 0);

    for (int i = 1; i <= 5; i++) stack_push(&s, i * 10);   /* forces realloc */
    CHECK("capacity grew past initial 2", s.capacity >= 5);
    CHECK("peek returns 50", stack_peek(&s, &v) && v == 50);

    int order_ok = 1;
    for (int i = 5; i >= 1; i--) {
        if (!stack_pop(&s, &v) || v != i * 10) order_ok = 0;
    }
    CHECK("pops come out in reverse order (LIFO)", order_ok);
    CHECK("stack empty again after popping all", stack_empty(&s));

    stack_free(&s);
}

static void test_queue(void) {
    printf("\n== Circular queue (FIFO) ==\n");
    Queue q;
    queue_init(&q);
    int v;

    CHECK("dequeue on empty returns 0", queue_dequeue(&q, &v) == 0);

    int filled = 1;
    for (int i = 1; i <= QUEUE_CAP; i++) if (!queue_enqueue(&q, i)) filled = 0;
    CHECK("can fill queue to capacity", filled);
    CHECK("enqueue on full returns 0", queue_enqueue(&q, 99) == 0);

    CHECK("first out is 1 (FIFO)", queue_dequeue(&q, &v) && v == 1);
    CHECK("second out is 2", queue_dequeue(&q, &v) && v == 2);

    /* front has moved, so these enqueues wrap around the array end */
    CHECK("enqueue wraps around (6)", queue_enqueue(&q, 6));
    CHECK("enqueue wraps around (7)", queue_enqueue(&q, 7));

    int expect[] = {3, 4, 5, 6, 7};
    int got[5], ok = 1;
    for (int i = 0; i < 5; i++) if (!queue_dequeue(&q, &got[i])) ok = 0;
    CHECK("order preserved across wrap-around: 3,4,5,6,7", ok && arrays_equal(got, expect, 5));
}

static void test_bst(void) {
    printf("\n== Binary search tree ==\n");
    TreeNode *root = NULL;
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) root = bst_insert(root, keys[i]);

    int out[20], idx = 0;
    bst_inorder(root, out, &idx);
    int sorted[] = {20, 30, 40, 50, 60, 70, 80};
    CHECK("inorder traversal is sorted", idx == 7 && arrays_equal(out, sorted, 7));
    CHECK("height of balanced 7-node tree is 3", bst_height(root) == 3);
    CHECK("search finds 60", bst_search(root, 60) != NULL);
    CHECK("search misses 65", bst_search(root, 65) == NULL);

    root = bst_insert(root, 50);              /* duplicate */
    idx = 0; bst_inorder(root, out, &idx);
    CHECK("duplicate insert is ignored (still 7 nodes)", idx == 7);

    root = bst_delete(root, 20);              /* leaf */
    CHECK("delete leaf 20", bst_search(root, 20) == NULL);

    root = bst_delete(root, 30);              /* one child (40) */
    CHECK("delete node with one child (30)", bst_search(root, 30) == NULL && bst_search(root, 40) != NULL);

    root = bst_delete(root, 50);              /* two children, the root */
    idx = 0; bst_inorder(root, out, &idx);
    int after[] = {40, 60, 70, 80};
    CHECK("delete root with two children keeps order", idx == 4 && arrays_equal(out, after, 4));

    bst_free(root);

    /* worst case: sorted input degenerates to a linked list */
    TreeNode *skewed = NULL;
    for (int i = 1; i <= 10; i++) skewed = bst_insert(skewed, i);
    CHECK("sorted insertion gives height 10 (worst case O(n))", bst_height(skewed) == 10);
    bst_free(skewed);
}

static void test_searching(void) {
    printf("\n== Linear and binary search ==\n");
    int unsorted[] = {9, 4, 7, 1, 8};
    int sorted[]   = {1, 3, 5, 7, 9, 11, 13};

    CHECK("linear search finds 7 at index 2", linear_search(unsorted, 5, 7) == 2);
    CHECK("linear search returns -1 when absent", linear_search(unsorted, 5, 100) == -1);
    CHECK("binary search finds 1 (first element)", binary_search(sorted, 7, 1) == 0);
    CHECK("binary search finds 13 (last element)", binary_search(sorted, 7, 13) == 6);
    CHECK("binary search finds 7 (middle)", binary_search(sorted, 7, 7) == 3);
    CHECK("binary search returns -1 when absent", binary_search(sorted, 7, 4) == -1);
    CHECK("binary search on empty array returns -1", binary_search(sorted, 0, 5) == -1);
}

int main(void) {
    printf("IDE202 Data Structures Evidence - test run\n");
    test_linked_list();
    test_stack();
    test_queue();
    test_bst();
    test_searching();

    printf("\n=============================\n");
    printf("Tests passed: %d / %d\n", tests_passed, tests_run);
    return (tests_passed == tests_run) ? 0 : 1;
}