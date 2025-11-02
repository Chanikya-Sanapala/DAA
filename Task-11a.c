#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int board[20], count = 0;

void queen(int row, int n);
int place(int row, int column);
void print(int n);

int main() {
    int n;

    printf(" - N Queens Problem Using Backtracking -\n");
    printf("\nEnter number of Queens (max 20): ");
    scanf("%d", &n);

    if (n < 1 || n > 20) {
        printf("Invalid input. Please enter a number between 1 and 20.\n");
        return 1;
    }

    queen(1, n);

    if (count == 0)
        printf("\nNo solutions found.\n");

    return 0;
}

// Function to check for proper positioning of queen
void queen(int row, int n) {
    for (int column = 1; column <= n; column++) {
        if (place(row, column)) {
            board[row] = column;
            if (row == n)
                print(n);
            else
                queen(row + 1, n);
        }
    }
}

// Function to check conflicts
int place(int row, int column) {
    for (int i = 1; i <= row - 1; i++) {
        if (board[i] == column || abs(board[i] - column) == abs(i - row))
            return 0;
    }
    return 1;
}

// Function to print the solution
void print(int n) {
    printf("\n\nSolution %d:\n\n", ++count);

    for (int i = 1; i <= n; i++)
        printf("\t%d", i);

    for (int i = 1; i <= n; i++) {
        printf("\n\n%d", i);
        for (int j = 1; j <= n; j++) {
            if (board[i] == j)
                printf("\tQ");
            else
                printf("\t-");
        }
    }
    printf("\n");
}