#include <stdio.h>
#include <stdlib.h>

static int total_nodes = 0;

// Function to print a subset
void printValues(int A[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%5d", A[i]);
    }
    printf("\n");
}

// Recursive function to find subsets that sum to target_sum
void subset_sum(int s[], int t[], int s_size, int t_size, int sum, int ite, int const target_sum) {
    total_nodes++;

    if (sum == target_sum) {
        printValues(t, t_size);
        return;
    }

    for (int i = ite; i < s_size; i++) {
        if (sum + s[i] <= target_sum) {
            t[t_size] = s[i];
            subset_sum(s, t, s_size, t_size + 1, sum + s[i], i + 1, target_sum);
        }
    }
}

// Wrapper function to initialize and call subset_sum
void generateSubsets(int s[], int size, int target_sum) {
    int* tuplet_vector = (int*)malloc(size * sizeof(int));
    if (tuplet_vector == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    subset_sum(s, tuplet_vector, size, 0, 0, 0, target_sum);
    free(tuplet_vector);
}

int main() {
    int set[] = { 5, 6, 12, 54, 2, 20, 15 };
    int size = sizeof(set) / sizeof(set[0]);
    int target = 25;

    printf("The set is:");
    printValues(set, size);

    printf("\nSubsets with sum = %d:\n", target);
    generateSubsets(set, size, target);

    printf("\nTotal Nodes generated: %d\n", total_nodes);
    return 0;
}