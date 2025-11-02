#include <stdio.h>
#include <stdlib.h>

#define N 3 // Size of the array

int arr[N]; // Input array

// Recursive function to generate all subsets
void allSubsets(int pos, int len, int subset[]) {
    if (pos == N) {
        // Print the subset
        printf("[");
        for (int i = 0; i < len; i++) {
            printf("%d", subset[i]);
            if (i < len - 1)
                printf(", ");
        }
        printf("]\n");
        return;
    }

    // Include the current element
    subset[len] = arr[pos];
    allSubsets(pos + 1, len + 1, subset);

    // Exclude the current element
    allSubsets(pos + 1, len, subset);
}

int main() {
    // Initialize the array
    arr[0] = 1;
    arr[1] = 2;
    arr[2] = 3;

    // Temporary array to store subsets
    int subset[N];

    printf("All subsets of the array:\n");
    allSubsets(0, 0, subset);

    return 0;
}