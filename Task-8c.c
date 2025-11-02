#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EDGES 25000
#define MAX_NODES 1000

typedef struct {
    int u, v, w;
} Edge;

int n, m;
Edge edges[MAX_EDGES];
int parent[MAX_NODES];

// Compare function for sorting edges in descending order (for maximum spanning tree)
int cmp(const void *a, const void *b) {
    Edge *x = (Edge *)a;
    Edge *y = (Edge *)b;
    return y->w - x->w;
}

// Find function with path compression
int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

// Kruskal's algorithm for Maximum Spanning Tree
void kruskal() {
    int i, u, v, cost = 0;

    qsort(edges, m, sizeof(Edge), cmp);

    for (i = 0; i < n; i++)
        parent[i] = i;

    printf("\nEdges in the Maximum Spanning Tree:\n");
    for (i = 0; i < m; i++) {
        u = find(edges[i].u);
        v = find(edges[i].v);
        if (u != v) {
            printf("%d - %d : %d\n", edges[i].u, edges[i].v, edges[i].w);
            parent[u] = v;
            cost += edges[i].w;
        }
    }

    printf("\nThe maximum spanning tree has a cost of %d.\n", cost);
}

int main() {
    int i;

    printf("Enter the number of nodes and edges: ");
    scanf("%d %d", &n, &m);

    printf("Enter the edges (u v w):\n");
    for (i = 0; i < m; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);
    }

    kruskal();

    return 0;
}