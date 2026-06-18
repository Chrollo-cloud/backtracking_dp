#include <stdlib.h>
#include "dp.h"

long long dp(Item *items, int n, long long capacity) {
    // Allocate 1D DP table (space optimized)
    long long *table = (long long *)calloc(capacity + 1, sizeof(long long));
    if (!table) return -1;

    for (int i = 0; i < n; i++) {
        // Traverse backwards to avoid using item twice
        for (long long w = capacity; w >= items[i].weight; w--) {
            long long with_item = table[w - items[i].weight] + items[i].value;
            if (with_item > table[w])
                table[w] = with_item;
        }
    }

    long long result = table[capacity];
    free(table);
    return result;
}