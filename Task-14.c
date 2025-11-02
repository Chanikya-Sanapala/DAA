#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { NO, YES } BOOL;

int N;
int vals[100];
int wts[100];
int cap = 0;
int mval = 0;
BOOL found = NO;

void getWeightAndValue(BOOL incl[], int *weight, int *value) {
    int w = 0, v = 0;
    for (int i = 0; i < N; ++i) {
        if (incl[i]) {
            w += wts[i];
            v += vals[i];
        }
    }
    *weight = w;
    *value = v;
}

void printSubset(BOOL incl[]) {
    int val = 0;
    printf("Included = { ");
    for (int i = 0; i < N; ++i) {
        if (incl[i]) {
            printf("%d ", wts[i]);
            val += vals[i];
        }
    }
    printf("}; Total value = %d\n", val);
}

void findKnapsack(BOOL incl[], int i) {
    int cwt, cval;
    getWeightAndValue(incl, &cwt, &cval);

    if (cwt <= cap) {
        if (cval > mval) {
            printSubset(incl);
            mval = cval;
            found = YES;
        }
    }

    if (i == N || cwt >= cap)
        return;

    BOOL use[100], nouse[100];
    memcpy(use, incl, sizeof(BOOL) * N);
    memcpy(nouse, incl, sizeof(BOOL) * N);

    use[i] = YES;
    nouse[i] = NO;

    findKnapsack(use, i + 1);
    findKnapsack(nouse, i + 1);
}

int main() {
    printf("Enter the number of elements: ");
    scanf("%d", &N);

    BOOL incl[100];

    for (int i = 0; i < N; ++i) {
        printf("Enter weight and value for element %d: ", i + 1);
        scanf("%d %d", &wts[i], &vals[i]);
        incl[i] = NO;
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &cap);

    printf("\nBest subset(s) within capacity %d:\n", cap);
    findKnapsack(incl, 0);

    if (!found)
        printf("No valid subset found within capacity.\n");

    return 0;
}