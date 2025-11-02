#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

// Swap function
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

// Generate random numbers
void generate_random(int a[], int n) {
    int i;
    srand(time(0));
    for (i = 0; i < n; i++)
        a[i] = rand() % 1000;
}

// Partition function for quicksort
int Partition(int a[], int l, int h) {
    int i = l + 1, j = h, p = l;
    while (1) {
        while (i <= h && a[i] < a[p]) i++;
        while (j >= l && a[j] > a[p]) j--;
        if (i >= j) break;
        swap(&a[i], &a[j]);
    }
    swap(&a[p], &a[j]);
    return j;
}

// Quicksort function
void Quicksort(int a[], int m, int n) {
    if (m < n) {
        int s = Partition(a, m, n);
        Quicksort(a, m, s - 1);
        Quicksort(a, s + 1, n);
    }
}

// Main function
int main() {
    int a[100000], i, ch, n;
    struct timeval t;
    double start, end;
    FILE *fp;

    printf("Enter the type of operation\n");
    printf("1 - Randomly generate numbers and quicksort\n");
    printf("2 - Enter the number of values to generate and sort\n");
    scanf("%d", &ch);

    switch (ch) {
        case 1:
            fp = fopen("quicksort.txt", "w");
            for (i = 10000; i <= 100000; i += 5000) {
                generate_random(a, i);
                gettimeofday(&t, NULL);
                start = t.tv_sec + (t.tv_usec / 1000000.0);
                Quicksort(a, 0, i - 1);
                gettimeofday(&t, NULL);
                end = t.tv_sec + (t.tv_usec / 1000000.0);
                printf("%d\t%lf\n", i, end - start);
                fprintf(fp, "%d\t%lf\n", i, end - start);
            }
            fclose(fp);
            break;

        case 2:
            printf("Enter the number of values to be generated\n");
            scanf("%d", &i);
            generate_random(a, i);
            gettimeofday(&t, NULL);
            start = t.tv_sec + (t.tv_usec / 1000000.0);
            Quicksort(a, 0, i - 1);
            gettimeofday(&t, NULL);
            end = t.tv_sec + (t.tv_usec / 1000000.0);
            printf("%d\t%lf\n", i, end - start);
            printf("The sorted array is:\n");
            for (n = 0; n < i; n++)
                printf("%d\t", a[n]);
            printf("\n");
            break;

        default:
            printf("Invalid choice\n");
    }

    return 0;
}