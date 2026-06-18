#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "backtracking.h"
#include "dp.h"

#define TIMEOUT 30

extern int timed_out;

Item* load_dataset(const char *filepath, int *n, long long *capacity) {
    FILE *f = fopen(filepath, "r");
    if (!f) {
        printf("❌ Cannot open file: %s\n", filepath);
        return NULL;
    }
    fscanf(f, "%d", n);
    fscanf(f, "%lld", capacity);

    Item *items = (Item *)malloc(*n * sizeof(Item));
    for (int i = 0; i < *n; i++) {
        fscanf(f, "%d %d", &items[i].weight, &items[i].value);
    }
    fclose(f);
    return items;
}

void run_both(const char *label, const char *filepath, FILE *rf) {
    int n;
    long long capacity;
    Item *items = load_dataset(filepath, &n, &capacity);
    if (!items) return;

    printf("\n📦 %s (%d items)\n", label, n);
    fprintf(rf, "\n--------------------------------------------\n");
    fprintf(rf, "Dataset: %s (%d items) | Capacity: %lld\n", label, n, capacity);

    // DP
    clock_t start = clock();
    long long dp_result = dp(items, n, capacity);
    double dp_time = (double)(clock() - start) / CLOCKS_PER_SEC;
    printf("  DP          : %lld (%.6f sec)\n", dp_result, dp_time);
    fprintf(rf, "  DP          : %lld | %.6f seconds\n", dp_result, dp_time);

    // Backtracking
    printf("  Backtracking: running...\n");
    start = clock();
    long long bt_result = backtracking(items, n, capacity, TIMEOUT);
    double bt_time = (double)(clock() - start) / CLOCKS_PER_SEC;

    if (timed_out) {
        printf("  Backtracking: TLE (>%ds)\n", TIMEOUT);
        fprintf(rf, "  Backtracking: TLE (>%ds) | >%.6f seconds\n", TIMEOUT, bt_time);
    } else {
        printf("  Backtracking: %lld (%.6f sec)\n", bt_result, bt_time);
        fprintf(rf, "  Backtracking: %lld | %.6f seconds\n", bt_result, bt_time);
    }

    printf("  Match       : %s\n", (!timed_out && bt_result == dp_result) ? "✅ YES" : "⚠️  N/A");

    free(items);
}

void run_dp_only(const char *label, const char *filepath, FILE *rf) {
    int n;
    long long capacity;
    Item *items = load_dataset(filepath, &n, &capacity);
    if (!items) return;

    printf("\n📦 %s (%d items)\n", label, n);
    fprintf(rf, "\n--------------------------------------------\n");
    fprintf(rf, "Dataset: %s (%d items) | Capacity: %lld\n", label, n, capacity);

    clock_t start = clock();
    long long dp_result = dp(items, n, capacity);
    double dp_time = (double)(clock() - start) / CLOCKS_PER_SEC;

    printf("  DP          : %lld (%.6f sec)\n", dp_result, dp_time);
    fprintf(rf, "  DP          : %lld | %.6f seconds\n", dp_result, dp_time);
    fprintf(rf, "  Backtracking: SKIPPED (not feasible for n>30)\n");

    free(items);
}

int main() {
    FILE *rf = fopen("../results/results.txt", "w");
    if (!rf) { printf("❌ Cannot create results file.\n"); return 1; }

    fprintf(rf, "===========================================\n");
    fprintf(rf, " Experiment: Backtracking vs DP\n");
    fprintf(rf, " 0/1 Knapsack - Pisinger Benchmark\n");
    fprintf(rf, " Timeout: %d seconds\n", TIMEOUT);
    fprintf(rf, "===========================================\n");

    printf("===========================================\n");
    printf(" Backtracking vs Dynamic Programming\n");
    printf(" 0/1 Knapsack - Pisinger Benchmark\n");
    printf("===========================================\n");

    // Both algorithms
    printf("\n>>> EXPERIMENT 1: Backtracking vs DP (small n)\n");
    fprintf(rf, "\n>>> EXPERIMENT 1: Backtracking vs DP\n");
    run_both("Small  n=15", "../data/bt_n15_parsed.txt", rf);
    run_both("Medium n=20", "../data/bt_n20_parsed.txt", rf);
    run_both("Large  n=25", "../data/bt_n25_parsed.txt", rf);
    run_both("XLarge n=30", "../data/bt_n30_parsed.txt", rf);

    // DP only scalability
    printf("\n>>> EXPERIMENT 2: DP Scalability (large n)\n");
    fprintf(rf, "\n>>> EXPERIMENT 2: DP Scalability\n");
    run_dp_only("DP n=50",  "../data/dp_n50_parsed.txt",  rf);
    run_dp_only("DP n=100", "../data/dp_n100_parsed.txt", rf);
    run_dp_only("DP n=200", "../data/dp_n200_parsed.txt", rf);
    run_dp_only("DP n=500", "../data/dp_n500_parsed.txt", rf);

    fprintf(rf, "\n===========================================\n");
    fprintf(rf, " TLE = Time Limit Exceeded (>%ds)\n", TIMEOUT);
    fprintf(rf, "===========================================\n");

    fclose(rf);
    printf("\n✅ Done! Results saved to results/results.txt\n");
    return 0;
}