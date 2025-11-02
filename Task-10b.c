#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100005

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

Node* graph[MAX_NODES];
int indegree[MAX_NODES];

// Function to add an edge to the graph
void addEdge(int u, int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = v;
    newNode->next = graph[u];
    graph[u] = newNode;
}

// Function to perform topological sort using BFS
void topologicalSort(int N) {
    int queue[MAX_NODES], front = 0, rear = 0;

    for (int i = 1; i <= N; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }

    int count = 0;
    while (front < rear) {
        int u = queue[front++];
        printf("%d ", u);
        count++;

        Node* temp = graph[u];
        while (temp != NULL) {
            int v = temp->vertex;
            indegree[v]--;
            if (indegree[v] == 0)
                queue[rear++] = v;
            temp = temp->next;
        }
    }

    if (count != N)
        printf("\nCycle detected. Topological sort not possible.");
    printf("\n");
}

int main() {
    int N, M;
    printf("Enter the number of nodes and edges: ");
    scanf("%d %d", &N, &M);

    for (int i = 1; i <= N; i++) {
        graph[i] = NULL;
        indegree[i] = 0;
    }

    printf("Enter the edges (u v):\n");
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v);
        indegree[v]++;
    }

    printf("Topological ordering: ");
    topologicalSort(N);

    return 0;
}