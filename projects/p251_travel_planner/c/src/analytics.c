#include "app.h"

static int compare_cost(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void cmd_stats(Store *store, char tokens[][TOKEN_MAX], int argc) {
    (void)tokens;
    if (argc != 0) {
        printf("ERR ARGS\n");
        return;
    }
    int total = 0;
    Leg *legs = store_all(store, &total);
    if (legs == NULL) {
        printf("ERR STATE\n");
        return;
    }
    long long total_dist = 0;
    long long total_cost = 0;
    long long total_mins = 0;
    long long mode_counts[MODE_COUNT];
    for (int m = 0; m < MODE_COUNT; m += 1) {
        mode_counts[m] = 0;
    }
    long long *costs = (long long *)malloc(sizeof(long long) * (size_t)(total > 0 ? total : 1));
    if (costs == NULL) {
        free(legs);
        printf("ERR STATE\n");
        return;
    }
    for (int i = 0; i < total; i += 1) {
        const Leg *leg = &legs[i];
        total_dist += leg->dist;
        total_cost += leg->cost;
        total_mins += leg->mins;
        costs[i] = leg->cost;
        for (int m = 0; m < MODE_COUNT; m += 1) {
            if (strcmp(leg->mode, mode_at(m)) == 0) {
                mode_counts[m] += 1;
            }
        }
    }

    long long median = 0;
    long long mean = 0;
    if (total > 0) {
        qsort(costs, (size_t)total, sizeof(long long), compare_cost);
        int middle = total / 2;
        if (total % 2 == 1) {
            median = costs[middle];
        } else {
            median = (costs[middle - 1] + costs[middle]) / 2;
        }
        mean = total_mins / (long long)total;
    }

    printf("COUNT %d\n", total);
    printf("DIST %lld\n", total_dist);
    printf("COST %lld\n", total_cost);
    printf("MINS %lld\n", total_mins);
    printf("MEDIAN_COST %lld\n", median);
    printf("MEAN_MINS %lld\n", mean);
    for (int m = 0; m < MODE_COUNT; m += 1) {
        printf("MODE %s %lld\n", mode_at(m), mode_counts[m]);
    }
    printf("OK STATS\n");
    free(costs);
    free(legs);
}
