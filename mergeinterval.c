#include <stdlib.h>

int cmp(const void *a, const void *b) {
    int *x = *(int **)a;
    int *y = *(int **)b;
    return x[0] - y[0];
}

int** merge(int** intervals, int n, int* colSize,
            int* returnSize, int** returnColSize) {

    qsort(intervals, n, sizeof(int*), cmp);

    int **ans = malloc(n * sizeof(int*));
    *returnColSize = malloc(n * sizeof(int));
    *returnSize = 0;

    for (int i = 0; i < n; i++) {

        if (*returnSize == 0 ||
            intervals[i][0] > ans[*returnSize-1][1]) {

            ans[*returnSize] = malloc(2 * sizeof(int));
            ans[*returnSize][0] = intervals[i][0];
            ans[*returnSize][1] = intervals[i][1];

            (*returnColSize)[*returnSize] = 2;
            (*returnSize)++;
        }
        else if (intervals[i][1] > ans[*returnSize-1][1]) {
            ans[*returnSize-1][1] = intervals[i][1];
        }
    }

    return ans;
}
