/*
 * 03_hash_table.c - IDE202 DSA evidence: hash table with separate chaining
 * Keys are strings, values are ints. The table doubles and rehashes when the
 * load factor would pass 0.75.
 *
 * Compile: gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined 03_hash_table.c -o 03_hash_table
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "test_util.h"

typedef struct Entry {
    char *key;
    int value;
    struct Entry *next;       /* chain of entries that share a bucket */
} Entry;

typedef struct {
    Entry **buckets;
    int nbuckets;
    int count;
} HashTable;

/* djb2 string hash */
static unsigned long hash_str(const char *s) {
    unsigned long h = 5381;
    int c;
    while ((c = (unsigned char)*s++)) h = ((h << 5) + h) + c;
    return h;
}

static char *dup_str(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (!p) { perror("malloc"); exit(1); }
    memcpy(p, s, n);
    return p;
}

HashTable *ht_create(int nbuckets) {
    HashTable *t = malloc(sizeof(HashTable));
    if (!t) { perror("malloc"); exit(1); }
    t->buckets = calloc(nbuckets, sizeof(Entry *));
    if (!t->buckets) { perror("calloc"); exit(1); }
    t->nbuckets = nbuckets;
    t->count = 0;
    return t;
}

/* O(n): moves every entry into a bigger bucket array */
static void ht_resize(HashTable *t, int newn) {
    Entry **nb = calloc(newn, sizeof(Entry *));
    if (!nb) { perror("calloc"); exit(1); }
    for (int i = 0; i < t->nbuckets; i++) {
        Entry *e = t->buckets[i];
        while (e) {
            Entry *next = e->next;
            unsigned long idx = hash_str(e->key) % newn;
            e->next = nb[idx];
            nb[idx] = e;
            e = next;
        }
    }
    free(t->buckets);
    t->buckets = nb;
    t->nbuckets = newn;
}

/* O(1) average, O(n) worst case (every key in one chain). Updates the value if the key exists. */
void ht_put(HashTable *t, const char *key, int value) {
    unsigned long idx = hash_str(key) % t->nbuckets;
    for (Entry *e = t->buckets[idx]; e; e = e->next)
        if (strcmp(e->key, key) == 0) { e->value = value; return; }

    if ((double)(t->count + 1) / t->nbuckets > 0.75) {
        ht_resize(t, t->nbuckets * 2);
        idx = hash_str(key) % t->nbuckets;
    }
    Entry *e = malloc(sizeof(Entry));
    if (!e) { perror("malloc"); exit(1); }
    e->key = dup_str(key);
    e->value = value;
    e->next = t->buckets[idx];
    t->buckets[idx] = e;
    t->count++;
}

/* O(1) average. Returns 1 and sets *out if found, else 0 */
int ht_get(const HashTable *t, const char *key, int *out) {
    unsigned long idx = hash_str(key) % t->nbuckets;
    for (Entry *e = t->buckets[idx]; e; e = e->next)
        if (strcmp(e->key, key) == 0) { *out = e->value; return 1; }
    return 0;
}

/* O(1) average. Returns 1 if a key was removed */
int ht_delete(HashTable *t, const char *key) {
    unsigned long idx = hash_str(key) % t->nbuckets;
    Entry *prev = NULL, *e = t->buckets[idx];
    while (e && strcmp(e->key, key) != 0) { prev = e; e = e->next; }
    if (!e) return 0;
    if (prev) prev->next = e->next; else t->buckets[idx] = e->next;
    free(e->key);
    free(e);
    t->count--;
    return 1;
}

int ht_longest_chain(const HashTable *t) {
    int best = 0;
    for (int i = 0; i < t->nbuckets; i++) {
        int len = 0;
        for (Entry *e = t->buckets[i]; e; e = e->next) len++;
        if (len > best) best = len;
    }
    return best;
}

void ht_free(HashTable *t) {
    for (int i = 0; i < t->nbuckets; i++) {
        Entry *e = t->buckets[i];
        while (e) { Entry *next = e->next; free(e->key); free(e); e = next; }
    }
    free(t->buckets);
    free(t);
}

/* ---------- tests ---------- */
static void test_basic(void) {
    printf("\n== Basic operations ==\n");
    HashTable *t = ht_create(8);
    int v;
    ht_put(t, "Pema", 78); ht_put(t, "Tashi", 85); ht_put(t, "Dorji", 91);
    CHECK("count is 3 after three inserts", t->count == 3);
    CHECK("get Tashi returns 85", ht_get(t, "Tashi", &v) && v == 85);
    CHECK("get missing key returns 0", ht_get(t, "Karma", &v) == 0);

    ht_put(t, "Tashi", 90);
    CHECK("updating an existing key changes value, not count", ht_get(t, "Tashi", &v) && v == 90 && t->count == 3);

    CHECK("delete existing key returns 1", ht_delete(t, "Pema") == 1);
    CHECK("deleted key is gone", ht_get(t, "Pema", &v) == 0 && t->count == 2);
    CHECK("delete missing key returns 0", ht_delete(t, "Pema") == 0);
    CHECK("other keys unaffected by delete", ht_get(t, "Dorji", &v) && v == 91);
    ht_free(t);
}

static void test_collisions(void) {
    printf("\n== Collisions (separate chaining) ==\n");
    /* pigeonhole: among 9 keys and 8 buckets, two must share a bucket */
    char keys[9][16];
    int a = -1, b = -1;
    for (int i = 0; i < 9; i++) snprintf(keys[i], sizeof keys[i], "key%d", i);
    for (int i = 0; i < 9 && a < 0; i++)
        for (int j = i + 1; j < 9; j++)
            if (hash_str(keys[i]) % 8 == hash_str(keys[j]) % 8) { a = i; b = j; break; }
    CHECK("found two keys that hash to the same bucket", a >= 0);

    HashTable *t = ht_create(8);
    int v;
    ht_put(t, keys[a], 111);
    ht_put(t, keys[b], 222);
    CHECK("table did not resize (2 keys, 8 buckets)", t->nbuckets == 8);
    CHECK("a colliding pair forms a chain of length 2", ht_longest_chain(t) == 2);
    CHECK("both colliding keys are still retrievable",
          ht_get(t, keys[a], &v) && v == 111 && ht_get(t, keys[b], &v) && v == 222);
    ht_delete(t, keys[a]);
    CHECK("deleting one colliding key keeps the other", ht_get(t, keys[b], &v) && v == 222);
    ht_free(t);
}

static void test_resize(void) {
    printf("\n== Resizing and rehashing ==\n");
    HashTable *t = ht_create(4);
    char key[16];
    for (int i = 0; i < 200; i++) { snprintf(key, sizeof key, "key%d", i); ht_put(t, key, i); }
    CHECK("200 keys stored", t->count == 200);
    CHECK("bucket array grew beyond the initial 4", t->nbuckets > 4);
    CHECK("load factor kept at or below 0.75", (double)t->count / t->nbuckets <= 0.75);

    int all_found = 1, v;
    for (int i = 0; i < 200; i++) {
        snprintf(key, sizeof key, "key%d", i);
        if (!ht_get(t, key, &v) || v != i) all_found = 0;
    }
    CHECK("every key still found with the right value after rehashing", all_found);
    printf("  (final size: %d buckets, longest chain: %d)\n", t->nbuckets, ht_longest_chain(t));
    ht_free(t);
}

static void test_word_count(void) {
    printf("\n== Application: word frequency counter ==\n");
    const char *words[] = {"to", "be", "or", "not", "to", "be", "that", "is", "the", "question", "to", "be"};
    HashTable *t = ht_create(8);
    for (int i = 0; i < 12; i++) {
        int c = 0;
        ht_get(t, words[i], &c);
        ht_put(t, words[i], c + 1);
    }
    int to = 0, be = 0, question = 0;
    ht_get(t, "to", &to); ht_get(t, "be", &be); ht_get(t, "question", &question);
    printf("  to=%d be=%d question=%d (distinct words: %d)\n", to, be, question, t->count);
    CHECK("\"to\" counted 3 times", to == 3);
    CHECK("\"be\" counted 3 times", be == 3);
    CHECK("\"question\" counted once", question == 1);
    CHECK("8 distinct words", t->count == 8);
    ht_free(t);
}

int main(void) {
    printf("IDE202 Hash Table Evidence\n");
    test_basic();
    test_collisions();
    test_resize();
    test_word_count();
    return test_summary();
}