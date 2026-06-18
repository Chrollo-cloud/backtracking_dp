#ifndef BACKTRACKING_H
#define BACKTRACKING_H

#include <time.h>

typedef struct {
    int weight;
    int value;
} Item;

extern int timed_out;

// Runs backtracking algorithm with timeout (in seconds)
// Returns the maximum value found, or -1 if timed out
long long backtracking(Item *items, int n, long long capacity, int timeout_seconds);

#endif