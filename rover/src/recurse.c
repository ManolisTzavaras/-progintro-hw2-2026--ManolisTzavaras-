#include "rover.h"

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static int solve_recurse_helper(const char *grid, int m, int i, int j) {
    int current = (grid[i * m + j] == 'S') ? 1 : 0;

    if (i == 0 && j == 0) {
        return current;
    }
    if (i == 0) {
        return solve_recurse_helper(grid, m, i, j - 1) + current;
    }
    if (j == 0) {
        return solve_recurse_helper(grid, m, i - 1, j) + current;
    }

    int left = solve_recurse_helper(grid, m, i, j - 1);
    int up   = solve_recurse_helper(grid, m, i - 1, j);

    return max_int(left, up) + current;
}

int solve_recurse(const char *grid, int n, int m) {
    return solve_recurse_helper(grid, m, n - 1, m - 1);
}
