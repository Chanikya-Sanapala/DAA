#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <omp.h>

// Simple merge function
void simple_merge(int a[], int low, int mid, int high) {
    int i = low, j = mid + 1, k = low;
    int c[10000];

    while (i <= mid && j <= high) {
        if (a[i] < a[j]) {
            c[k++] = a[i++];
        } else {
            c[k++] = a[j++];
        }
    }

    while (i <= mid) {
        c[k++] = a[i++];
    }

    while (j <= high) {
        c[k++] = a[j++];
    }

    for (k = low; k <= high; k++) {
        a[k] = c[k];
    }
}

// Recursive merge sort with OpenMP
void merge(int a[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            merge(a, low, mid);

            #pragma omp section
            merge(a, mid + 1, high);
        }

        simple_merge(a, low, mid, high);
    }
}

// Generate random numbers
void getnumber(int a[], int n) {
    for (int i = 0; i < n; i++)
        a[i] = rand() % 10000;
}

// Main function
int main() {
    FILE *fp;
    int a[10000], i;
    struct timeval tv;
    double start, end, elapse;

    fp = fopen("m.txt", "w");
    printf("Num\tTime\n");

    for (i = 100; i < 10000; i += 100) {
        getnumber(a, i);
        gettimeofday(&tv, NULL);
        start = tv.tv_sec + (tv.tv_usec / 1000000.0);

        merge(a, 0, i - 1);

        gettimeofday(&tv, NULL);
        end = tv.tv_sec + (tv.tv_usec / 1000000.0);
        elapse = end - start;

        if (elapse >= 0)
            fprintf(fp, "%d\t%lf\n", i, elapse);

        printf("%d\t%lf\n", i, elapse);
    }

    fclose(fp);
    // system("gnuplot"); // Uncomment if gnuplot is configured
    return 0;
}