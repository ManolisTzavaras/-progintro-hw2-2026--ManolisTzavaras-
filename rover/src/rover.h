
#ifndef ROVER_H
#define ROVER_H

int solve_recurse(const char *grid, int n, int m);
int solve_memoize(const char *grid, int n, int m);
int solve_dp(const char *grid, int n, int m);
int solve_minrovers(char *grid, int n, int m);

#endif
