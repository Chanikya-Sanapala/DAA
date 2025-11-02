#include <stdio.h>

int a[10][10], visited[10], n, cost = 0;

void get();
void mincost(int city);
int least(int c);
void put();

void get() {
    int i, j;
    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("\nEnter Cost Matrix:\n");
    for (i = 0; i < n; i++) {
        printf("Row %d: ", i + 1);
        for (j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);
        }
        visited[i] = 0;
    }

    printf("\nCost Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }
}

void mincost(int city) {
    int ncity;
    visited[city] = 1;
    printf("%d -> ", city + 1);

    ncity = least(city);

    if (ncity == -1) {
        printf("%d", 1); // Return to starting city
        cost += a[city][0];
        return;
    }

    mincost(ncity);
}

int least(int c) {
    int i, nc = -1;
    int min = 9999;

    for (i = 0; i < n; i++) {
        if (a[c][i] != 0 && visited[i] == 0 && a[c][i] < min) {
            min = a[c][i];
            nc = i;
        }
    }

    if (nc != -1)
        cost += min;

    return nc;
}

void put() {
    printf("\n\nMinimum cost: %d\n", cost);
}

int main() {
    get();
    printf("\nPath:\n");
    mincost(0);
    put();
    return 0;
}