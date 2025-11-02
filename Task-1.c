EX1//Constant Complexity - O(1)

#include <stdio.h>
int main() {
    int a = 4;
    int b = 6;
    int c;
    c = a + b;
    printf("%d\n", c);  // Corrected: added quotes around format specifier
    return 0;
}


EX2//Linear Time – O(n)

// Loop increments by constant → O(n)
for (int i = 1; i <= n; i += c) {
    // some expressions
}

// Inner loop breaks immediately → still O(n)
if (n == 1)
    return;
for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
        printf("*");
        break;
    }
}

// Simple loop → O(n)
int m = 0;
for (int i = 0; i < n; i++) {
    m = m + 1;
}

EX3//Quadratic Time – O(n²)

// Nested loops → O(n²)
for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
        printf("VELTECH\n");
    }
}

// Selection/Insertion sort patterns
for (int i = 1; i <= n; i += c) {
    for (int j = 1; j <= n; j += c) {
        // some expressions
    }
}

// Combined linear + quadratic
int m = 0;
for (int i = 0; i < n; i++) {
    m = m + 1;  // O(n)
}
for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        m = m + 1;  // O(n²)
    }
}

EX4: Logarithmic Time – O(log n)

// Loop multiplies → O(log n)
for (int i = 1; i <= n; i *= c) {
    // some expressions
}

// Loop divides → O(log n)
for (int i = n; i > 0; i /= c) {
    // some expressions
}

EX5: Log-Linear Time – O(n log n)

// Merge Sort recurrence: T(n) = 2T(n/2) + O(n)
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        // merge logic here
    }
}

EX6: Exponential Time – O(2ⁿ)

// Recursive subset generation → O(2ⁿ)
void generateSubsets(int arr[], int n, int index) {
    if (index == n) {
        // print subset
        return;
    }
    generateSubsets(arr, n, index + 1); // exclude
    generateSubsets(arr, n, index + 1); // include
}

EX7: Cubic Time – O(n³)

int m = 0;
for (int i = n / 2; i < n; i++) {
    for (int j = n / 2; j < n; j++) {
        for (int k = 0; k < n; k++) {
            m = m + 1;
        }
    }
}