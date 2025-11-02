#include <stdio.h>
#define INFINITY 9999
#define MAX 10

int hasNegativeEdge(int Graph[MAX][MAX], int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (Graph[i][j] < 0)
                return 1;
    return 0;
}

void Dijkstra(int Graph[MAX][MAX], int n, int start) {
    if (hasNegativeEdge(Graph, n)) {
        printf("Not applicable: Graph contains negative edge weights.\n");
        return;
    }

    int cost[MAX][MAX], distance[MAX], pred[MAX];
    int visited[MAX], count, mindistance, nextnode = -1, i, j;

    // Create cost matrix
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            cost[i][j] = (Graph[i][j] == 0 && i != j) ? INFINITY : Graph[i][j];

    for (i = 0; i < n; i++) {
        distance[i] = cost[start][i];
        pred[i] = start;
        visited[i] = 0;
    }

    distance[start] = 0;
    visited[start] = 1;
    count = 1;

    while (count < n - 1) {
        mindistance = INFINITY;
        nextnode = -1;

        for (i = 0; i < n; i++) {
            if (distance[i] < mindistance && !visited[i]) {
                mindistance = distance[i];
                nextnode = i;
            }
        }

        if (nextnode == -1) break; // No reachable unvisited node

        visited[nextnode] = 1;

        for (i = 0; i < n; i++) {
            if (!visited[i] && mindistance + cost[nextnode][i] < distance[i]) {
                distance[i] = mindistance + cost[nextnode][i];
                pred[i] = nextnode;
            }
        }
        count++;
    }

    // Print distances
    printf("Shortest distances from node %d:\n", start);
    for (i = 0; i < n; i++) {
        if (i != start) {
            printf("To %d: %d\n", i, distance[i]);
        }
    }
}

int main() {
    int Graph[MAX][MAX], i, j, n = 7, u = 0;

    int GraphData[MAX][MAX] = {
        {0, 0, 1, 2, 0, 0, 0},
        {0, 0, 2, 0, 0, 3, 0},
        {1, 2, 0, 1, 3, 0, 0},
        {2, 0, 1, 0, 0, 0, 1},
        {0, 0, 3, 0, 0, 2, 0},
        {0, 3, 0, 0, 2, 0, 1},
        {0, 0, 0, 1, 0, 1, 0}
    };

    // Copy graph data
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            Graph[i][j] = GraphData[i][j];

    Dijkstra(Graph, n, u);
    return 0;
}