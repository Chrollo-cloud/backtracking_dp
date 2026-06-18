#include <time.h>
#include "backtracking.h"

static long long best_value;
static clock_t start_time;
static int timeout_limit;
int timed_out = 0;

static void solve(Item *items, int n, long long capacity,
                  int index, long long current_weight, long long current_value) {
    // Check timeout every time we reach a leaf or prune
    if (timed_out) return;

    double elapsed = (double)(clock() - start_time) / CLOCKS_PER_SEC;
    if (elapsed >= timeout_limit) {
        timed_out = 1;
        return;
    }

    if (index == n) {
        if (current_value > best_value)
            best_value = current_value;
        return;
    }

    // Take item
    if (current_weight + items[index].weight <= capacity) {
        solve(items, n, capacity, index + 1,
              current_weight + items[index].weight,
              current_value + items[index].value);
    }

    // Skip item
    if (!timed_out)
        solve(items, n, capacity, index + 1, current_weight, current_value);
}

long long backtracking(Item *items, int n, long long capacity, int timeout_seconds) {
    best_value = 0;
    timed_out = 0;
    start_time = clock();
    timeout_limit = timeout_seconds;
    solve(items, n, capacity, 0, 0, 0);
    return best_value;
}