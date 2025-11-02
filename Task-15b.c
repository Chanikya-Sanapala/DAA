#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define V 6

int min(int a, int b) {
    return a < b ? a : b;
}

bool dfs(int graph[V][V], int source, int sink, bool visited[], int parent[]) {
    visited[source] = true;

    for (int v = 0; v < V; v++) {
        if (!visited[v] && graph[source][v] > 0) {
            parent[v] = source;
            if (v == sink || dfs(graph, v, sink, visited, parent))
                return true;
        }
    }

    return false;
}

int fordFulkerson(int graph[V][V], int source, int sink) {
    int residualGraph[V][V];
    int parent[V];
    bool visited[V];
    int maxFlow = 0;

    // Initialize residual graph
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            residualGraph[i][j] = graph[i][j];

    while (true) {
        for (int i = 0; i < V; i++) {
            visited[i] = false;
            parent[i] = -1;
        }

        if (!dfs(residualGraph, source, sink, visited, parent))
            break;

        int pathFlow = INT_MAX;
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            pathFlow = min(pathFlow, residualGraph[u][v]);
        }

        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            residualGraph[u][v] -= pathFlow;
            residualGraph[v][u] += pathFlow;
        }

        maxFlow += pathFlow;
    }

    return maxFlow;
}

int main() {
    int graph[V][V] = {
        {0, 16, 13, 0, 0, 0},
        {0, 0, 10, 12, 0, 0},
        {0, 4, 0, 0, 14, 0},
        {0, 0, 9, 0, 0, 20},
        {0, 0, 0, 7, 0, 4},
        {0, 0, 0, 0, 0, 0}
    };

    int source = 0, sink = 5;
    int maxFlow = fordFulkerson(graph, source, sink);

    printf("Maximum flow in the graph: %d\n", maxFlow);
    return 0;
}