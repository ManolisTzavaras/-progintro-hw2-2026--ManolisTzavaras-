
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rover.h"

typedef enum {
    MODE_RECURSE,
    MODE_MEMOIZE,
    MODE_DP,
    MODE_MINROVERS
} Mode;

static void print_usage(void) {
    fprintf(stderr, "Usage: ./rover [--mode=recurse|memoize|dp|minrovers]\n");
}

static void print_input_error(void) {
    fprintf(stderr, "Input error!\n");
}

int main(int argc, char *argv[]) {
    Mode mode = MODE_DP; /* default επιλογή */

    if (argc > 2) {
        print_usage();
        return 1;
    }

    if (argc == 2) {
        if (strcmp(argv[1], "--mode=recurse") == 0) {
            mode = MODE_RECURSE;
        } else if (strcmp(argv[1], "--mode=memoize") == 0) {
            mode = MODE_MEMOIZE;
        } else if (strcmp(argv[1], "--mode=dp") == 0) {
            mode = MODE_DP;
        } else if (strcmp(argv[1], "--mode=minrovers") == 0) {
            mode = MODE_MINROVERS;
        } else {
            print_usage();
            return 1;
        }
    }

    int n, m;
    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || m <= 0) {
        print_input_error();
        return 1;
    }

    size_t total_cells = (size_t)n * (size_t)m;
    char *grid = malloc(total_cells * sizeof(char));
    if (grid == NULL) {
        fprintf(stderr, "Memory allocation error!\n");
        return 1;
    }

    for (size_t i = 0; i < total_cells; i++) {
        char ch;
        if (scanf(" %c", &ch) != 1 || (ch != 'S' && ch != '.')) {
            free(grid);
            print_input_error();
            return 1;
        }
        grid[i] = ch;
    }

    if (mode == MODE_RECURSE) {
        int result = solve_recurse(grid, n, m);
        printf("Maximum number of samples to pick up is: %d\n", result);
    } else if (mode == MODE_MEMOIZE) {
        if (solve_memoize(grid, n, m) < 0) {
            free(grid);
            return 1;
        }
    } else if (mode == MODE_DP) {
        if (solve_dp(grid, n, m) < 0) {
            free(grid);
            return 1;
        }
    } else if (mode == MODE_MINROVERS) {
        if (solve_minrovers(grid, n, m) < 0) {
            free(grid);
            return 1;
        }
    }

    free(grid);
    return 0;
}
