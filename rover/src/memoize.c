
#include <stdio.h>
#include <stdlib.h>
#include "rover.h"

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static int memoize_helper(const char *grid, int *memo, int m, int i, int j) {
    int idx = i * m + j;
    if (memo[idx] != -1) {
        return memo[idx];
    }

    int current = (grid[idx] == 'S') ? 1 : 0;

    if (i == 0 && j == 0) {
        memo[idx] = current;
    } else if (i == 0) {
        memo[idx] = memoize_helper(grid, memo, m, i, j - 1) + current;
    } else if (j == 0) {
        memo[idx] = memoize_helper(grid, memo, m, i - 1, j) + current;
    } else {
        int left = memoize_helper(grid, memo, m, i, j - 1);
        int up   = memoize_helper(grid, memo, m, i - 1, j);
        memo[idx] = max_int(left, up) + current;
    }

    return memo[idx];
}

int solve_memoize(const char *grid, int n, int m) {
    size_t total_cells = (size_t)n * (size_t)m;
    int *memo = malloc(total_cells * sizeof(int));
    if (memo == NULL) {
        fprintf(stderr, "Memory allocation error!\n");
        return -1;
    }

    for (size_t i = 0; i < total_cells; i++) {
        memo[i] = -1;
    }

    int max_samples = memoize_helper(grid, memo, m, n - 1, m - 1);

    /* Ανακατασκευή της διαδρομής από το (n-1, m-1) προς το (0, 0) */
    size_t path_len = (size_t)n + (size_t)m - 1;
    int *path_r = malloc(path_len * sizeof(int));
    int *path_c = malloc(path_len * sizeof(int));
    if (path_r == NULL || path_c == NULL) {
        free(memo);
        free(path_r);
        free(path_c);
        fprintf(stderr, "Memory allocation error!\n");
        return -1;
    }

    int r = n - 1;
    int c = m - 1;
    size_t k = path_len;

    while (r > 0 || c > 0) {
        k--;
        path_r[k] = r;
        path_c[k] = c;

        if (r == 0) {
            c--;
        } else if (c == 0) {
            r--;
        } else if (memo[(r - 1) * m + c] >= memo[r * m + (c - 1)]) {
            r--;
        } else {
            c--;
        }
    }
    k--;
    path_r[k] = 0;
    path_c[k] = 0;

    /* Εκτύπωση διαδρομής */
    printf("Path is: ");
    for (size_t i = 0; i < path_len; i++) {
        int row = path_r[i];
        int col = path_c[i];
        int idx = row * m + col;

        if (i > 0) {
            printf("--> ");
        }
        printf("%c(%d,%d)/%d", grid[idx], row + 1, col + 1, memo[idx]);
    }
    printf("\n");
    printf("Picked up %d samples\n", max_samples);

    free(path_r);
    free(path_c);
    free(memo);
    return max_samples;
}
