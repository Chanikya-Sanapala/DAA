#include <stdio.h>
#include <stdbool.h>

#define N 4

bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);

// Function to print the solution matrix
void printSolution(int sol[N][N]) {
    printf("\nSolution Path (1 = path taken):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf(" %d ", sol[i][j]);
        printf("\n");
    }
}

// Function to check if x, y is a valid move
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Main function to solve the maze
bool solveMaze(int maze[N][N]) {
    int sol[N][N] = { {0} };

    if (!solveMazeUtil(maze, 0, 0, sol)) {
        printf("Solution doesn't exist.\n");
        return false;
    }

    printSolution(sol);
    return true;
}

// Recursive utility function to solve the maze
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If destination is reached
    if (x == N - 1 && y == N - 1 && maze[x][y] == 1) {
        sol[x][y] = 1;
        return true;
    }

    if (isSafe(maze, x, y)) {
        if (sol[x][y] == 1)  // Already visited
            return false;

        sol[x][y] = 1;

        // Move right
        if (solveMazeUtil(maze, x, y + 1, sol))
            return true;

        // Move down
        if (solveMazeUtil(maze, x + 1, y, sol))
            return true;

        // Backtrack
        sol[x][y] = 0;
        return false;
    }

    return false;
}

int main() {
    int maze[N][N] = {
        { 1, 0, 0, 0 },
        { 1, 1, 0, 1 },
        { 0, 1, 0, 0 },
        { 1, 1, 1, 1 }
    };

    solveMaze(maze);
    return 0;
}