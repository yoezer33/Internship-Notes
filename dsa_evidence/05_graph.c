/*
 * 05_graph.c - IDE202 DSA evidence: graph (adjacency list), BFS, DFS, shortest path
 * Undirected, unweighted graph with up to MAXV vertices.
 * V = number of vertices, E = number of edges.
 *
 * Compile: gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined 05_graph.c -o 05_graph
 */
#include <stdio.h>
#include <stdlib.h>
#include "test_util.h"

#define MAXV 10

typedef struct AdjNode {
    int to;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int n;
    AdjNode *adj[MAXV];
} Graph;

void graph_init(Graph *g, int n) {
    g->n = n;
    for (int i = 0; i < MAXV; i++) g->adj[i] = NULL;
}

static void add_directed(Graph *g, int from, int to) {
    AdjNode *node = malloc(sizeof(AdjNode));
    if (!node) { perror("malloc"); exit(1); }
    node->to = to;
    node->next = NULL;
    if (g->adj[from] == NULL) { g->adj[from] = node; return; }
    AdjNode *cur = g->adj[from];
    while (cur->next) cur = cur->next;          /* append, so neighbours keep insertion order */
    cur->next = node;
}

/* O(degree) because of the append */
void graph_add_edge(Graph *g, int u, int v) {
    add_directed(g, u, v);
    add_directed(g, v, u);
}

void graph_free(Graph *g) {
    for (int i = 0; i < g->n; i++) {
        AdjNode *cur = g->adj[i];
        while (cur) { AdjNode *next = cur->next; free(cur); cur = next; }
        g->adj[i] = NULL;
    }
}

/* Breadth-first search: O(V + E). Visits vertices level by level using a queue.
 * Writes the visiting order into out[] and returns how many vertices were reached. */
int bfs_order(const Graph *g, int start, int out[]) {
    int visited[MAXV] = {0}, queue[MAXV], head = 0, tail = 0, count = 0;
    visited[start] = 1;
    queue[tail++] = start;
    while (head < tail) {
        int u = queue[head++];
        out[count++] = u;
        for (AdjNode *e = g->adj[u]; e; e = e->next)
            if (!visited[e->to]) { visited[e->to] = 1; queue[tail++] = e->to; }
    }
    return count;
}

/* Depth-first search: O(V + E). Goes as deep as possible first (recursion = the call stack). */
static void dfs_rec(const Graph *g, int u, int visited[], int out[], int *count) {
    visited[u] = 1;
    out[(*count)++] = u;
    for (AdjNode *e = g->adj[u]; e; e = e->next)
        if (!visited[e->to]) dfs_rec(g, e->to, visited, out, count);
}
int dfs_order(const Graph *g, int start, int out[]) {
    int visited[MAXV] = {0}, count = 0;
    dfs_rec(g, start, visited, out, &count);
    return count;
}

/* Shortest path in an unweighted graph = BFS with parent pointers. O(V + E).
 * Fills path[] with vertices from src to dst and returns the number of EDGES, or -1 if unreachable. */
int shortest_path(const Graph *g, int src, int dst, int path[]) {
    int parent[MAXV], visited[MAXV] = {0}, queue[MAXV], head = 0, tail = 0;
    for (int i = 0; i < MAXV; i++) parent[i] = -1;
    visited[src] = 1;
    queue[tail++] = src;
    while (head < tail) {
        int u = queue[head++];
        if (u == dst) break;
        for (AdjNode *e = g->adj[u]; e; e = e->next)
            if (!visited[e->to]) { visited[e->to] = 1; parent[e->to] = u; queue[tail++] = e->to; }
    }
    if (!visited[dst]) return -1;
    int len = 0, rev[MAXV];
    for (int v = dst; v != -1; v = parent[v]) rev[len++] = v;
    for (int i = 0; i < len; i++) path[i] = rev[len - 1 - i];
    return len - 1;
}

/* O(V + E) */
int count_components(const Graph *g) {
    int visited[MAXV] = {0}, comps = 0, scratch[MAXV];
    for (int v = 0; v < g->n; v++) {
        if (!visited[v]) {
            int count = 0;
            int seen[MAXV] = {0};
            dfs_rec(g, v, seen, scratch, &count);
            for (int i = 0; i < count; i++) visited[scratch[i]] = 1;
            comps++;
        }
    }
    return comps;
}

static int arrays_equal(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++) if (a[i] != b[i]) return 0;
    return 1;
}

static void test_traversals(void) {
    printf("\n== BFS, DFS and shortest path ==\n");
    /* 0-1, 0-2, 1-3, 2-3, 3-4 */
    Graph g;
    graph_init(&g, 5);
    graph_add_edge(&g, 0, 1); graph_add_edge(&g, 0, 2);
    graph_add_edge(&g, 1, 3); graph_add_edge(&g, 2, 3);
    graph_add_edge(&g, 3, 4);

    int out[MAXV], n;
    int bfs_expect[] = {0, 1, 2, 3, 4};
    n = bfs_order(&g, 0, out);
    CHECK("BFS from 0 visits 0,1,2,3,4 (level by level)", n == 5 && arrays_equal(out, bfs_expect, 5));

    int dfs_expect[] = {0, 1, 3, 2, 4};
    n = dfs_order(&g, 0, out);
    CHECK("DFS from 0 visits 0,1,3,2,4 (deep first)", n == 5 && arrays_equal(out, dfs_expect, 5));

    int path[MAXV], len = shortest_path(&g, 0, 4, path);
    int path_expect[] = {0, 1, 3, 4};
    CHECK("shortest path 0 -> 4 has 3 edges", len == 3);
    CHECK("shortest path 0 -> 4 is 0,1,3,4", len == 3 && arrays_equal(path, path_expect, 4));
    CHECK("path from a vertex to itself has 0 edges", shortest_path(&g, 2, 2, path) == 0);
    CHECK("graph with one component is connected", count_components(&g) == 1);
    graph_free(&g);
}

static void test_disconnected(void) {
    printf("\n== Disconnected graph ==\n");
    /* 0-1-2-3 and 4-5 are separate */
    Graph g;
    graph_init(&g, 6);
    graph_add_edge(&g, 0, 1); graph_add_edge(&g, 1, 2); graph_add_edge(&g, 2, 3);
    graph_add_edge(&g, 4, 5);
    int path[MAXV], out[MAXV];
    CHECK("two components counted", count_components(&g) == 2);
    CHECK("no path between components (returns -1)", shortest_path(&g, 0, 5, path) == -1);
    CHECK("BFS from 0 reaches only its own component (4 vertices)", bfs_order(&g, 0, out) == 4);
    CHECK("path 0 -> 3 has 3 edges", shortest_path(&g, 0, 3, path) == 3);
    graph_free(&g);
}

static void demo_bhutan(void) {
    printf("\n== Demo: illustrative Bhutan road network (not a complete map) ==\n");
    const char *town[] = {"Thimphu", "Paro", "Punakha", "Wangdue", "Trongsa", "Haa", "Phuentsholing"};
    Graph g;
    graph_init(&g, 7);
    graph_add_edge(&g, 0, 1);   /* Thimphu - Paro */
    graph_add_edge(&g, 0, 2);   /* Thimphu - Punakha */
    graph_add_edge(&g, 2, 3);   /* Punakha - Wangdue */
    graph_add_edge(&g, 3, 4);   /* Wangdue - Trongsa */
    graph_add_edge(&g, 1, 5);   /* Paro - Haa */
    graph_add_edge(&g, 0, 6);   /* Thimphu - Phuentsholing */

    int out[MAXV], n = bfs_order(&g, 0, out);
    printf("  BFS from Thimphu: ");
    for (int i = 0; i < n; i++) printf("%s%s", town[out[i]], i + 1 < n ? " -> " : "\n");

    int path[MAXV], len = shortest_path(&g, 1, 4, path);
    printf("  Shortest route Paro to Trongsa (%d road links): ", len);
    for (int i = 0; i <= len; i++) printf("%s%s", town[path[i]], i < len ? " -> " : "\n");

    int expect[] = {1, 0, 2, 3, 4};
    CHECK("Paro to Trongsa goes Paro,Thimphu,Punakha,Wangdue,Trongsa", len == 4 && arrays_equal(path, expect, 5));
    graph_free(&g);
}

int main(void) {
    printf("IDE202 Graph Evidence\n");
    test_traversals();
    test_disconnected();
    demo_bhutan();
    return test_summary();
}