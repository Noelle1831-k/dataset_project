#include "app.h"

void format_row(const Vendor *vendor, char *buffer, size_t size) {
    snprintf(buffer, size, "%d %s %c %d %lld", vendor->id, vendor->name,
             vendor->tier, vendor->score, vendor->spend);
}

long long total_spend(const Store *store) {
    long long total = 0;
    int index = 0;
    while (index < store->count) {
        total += store->items[index].spend;
        index += 1;
    }
    return total;
}

long long total_score(const Store *store) {
    long long total = 0;
    int index = 0;
    while (index < store->count) {
        total += store->items[index].score;
        index += 1;
    }
    return total;
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int median_score(const Store *store) {
    if (store->count == 0) {
        return 0;
    }
    int *scores = (int *)malloc(sizeof(int) * (size_t)store->count);
    if (scores == NULL) {
        return 0;
    }
    int index = 0;
    while (index < store->count) {
        scores[index] = store->items[index].score;
        index += 1;
    }
    qsort(scores, (size_t)store->count, sizeof(int), compare_ints);
    int median = scores[(store->count - 1) / 2];
    free(scores);
    return median;
}

void tier_totals(const Store *store, int totals[3]) {
    totals[0] = store_tier_count(store, 'A');
    totals[1] = store_tier_count(store, 'B');
    totals[2] = store_tier_count(store, 'C');
}
