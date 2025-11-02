#include <stdio.h>
#define MAX_NODES 1000
#define INF 1000000000

int n = 6; // Number of nodes
int capacity[MAX_NODES][MAX_NODES];
int flow[MAX_NODES][MAX_NODES];
int color[MAX_NODES];
int pred[MAX_NODES];

enum { WHITE, GRAY, BLACK };

int min(int x, int y) {
    return x < y ? x : y;
}

int head, tail;
int q[MAX_NODES];

void enqueue(int x) {
    q[tail++] = x;
    color[x] = GRAY;
}

int dequeue() {
    int x = q[head++];
    color[x] = BLACK;
    return x;
}

// BFS to find augmenting path
int bfs(int start, int target) {
    for (int i = 0; i < n; i++) {
        color[i] = WHITE;
        pred[i] = -1;
    }
    head = tail = 0;
    enqueue(start);

    while (head < tail) {
        int u = dequeue();
        for (int v = 0; v < n; v++) {
            if (color[v] == WHITE && capacity[u][v] - flow[u][v] > 0) {
                enqueue(v);
                pred[v] = u;
                if (v == target) return 1;
            }
        }
    }
    return 0;
}

// Ford-Fulkerson using BFS
int fordFulkerson(int source, int sink) {
    int max_flow = 0;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            flow[i][j] = 0;

    while (bfs(source, sink)) {
        int increment = INF;
        for (int u = sink; pred[u] >= 0; u = pred[u])
            increment = min(increment, capacity[pred[u]][u] - flow[pred[u]][u]);

        for (int u = sink; pred[u] >= 0; u = pred[u]) {
            flow[pred[u]][u] += increment;
            flow[u][pred[u]] -= increment;
        }

        max_flow += increment;
    }

    return max_flow;
}

int main() {
    // Initialize capacity matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            capacity[i][j] = 0;

    // Sample graph
    capacity[0][1] = 18;
    capacity[0][4] = 13;
    capacity[1][2] = 19;
    capacity[2][4] = 17;
    capacity[2][5] = 12;
    capacity[3][5] = 15;
    capacity[4][2] = 17;
    capacity[4][3] = 14;

    int source = 0, sink = 5;
    int maxFlow = fordFulkerson(source, sink);

    printf("Max Flow: %d\n", maxFlow);
    return 0;
}