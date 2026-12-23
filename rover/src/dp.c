
#include <stdio.h>
#include <stdlib.h>
#include "rover.h"

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int solve_dp(const char *grid, int n, int m) {
    size_t total_cells = (size_t)n * (size_t)m;
    int *dp = malloc(total_cells * sizeof(int));
    if (dp == NULL) {
        fprintf(stderr, "Memory allocation error!\n");
        return -1;
    }

    /* Επαναληπτική συμπλήρωση του πίνακα dp (bottom-up) */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int idx = i * m + j;
            int current = (grid[idx] == 'S') ? 1 : 0;

            if (i == 0 && j == 0) {
                dp[idx] = current;
            } else if (i == 0) {
                dp[idx] = dp[idx - 1] + current;
            } else if (j == 0) {
                dp[idx] = dp[idx - m] + current;
            } else {
                int left = dp[idx - 1];
                int up   = dp[idx - m];
                dp[idx] = max_int(left, up) + current;
            }
        }
    }

    int max_samples = dp[total_cells - 1];

    /* Ανακατασκευή της διαδρομής από το (n-1, m-1) προς το (0, 0) */
    size_t path_len = (size_t)n + (size_t)m - 1;
    int *path_r = malloc(path_len * sizeof(int));
    int *path_c = malloc(path_len * sizeof(int));
    if (path_r == NULL || path_c == NULL) {
        free(dp);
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
        } else if (dp[(r - 1) * m + c] >= dp[r * m + (c - 1)]) {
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
        printf("%c(%d,%d)/%d", grid[idx], row + 1, col + 1, dp[idx]);
    }
    printf("\n");
    printf("Picked up %d samples\n", max_samples);

    free(path_r);
    free(path_c);
    free(dp);
    return max_samples;
}
