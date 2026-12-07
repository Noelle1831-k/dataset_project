#include "app.h"

static int compare_size(const void *left, const void *right) {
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

void summarize(State *st, Aggregate *agg) {
    long long sizes[MAX_FOLDERS];
    long long count = (long long)st->count;
    agg->count = count;
    agg->total = 0;
    agg->mean = 0;
    agg->median = 0;
    agg->largest = 0;
    agg->smallest = 0;
    agg->outliers = 0;
    if (count == 0) {
        return;
    }
    for (int i = 0; i < st->count; i += 1) {
        sizes[i] = st->folders[i].size;
        agg->total += sizes[i];
    }
    agg->mean = agg->total / count;
    qsort(sizes, (size_t)count, sizeof(long long), compare_size);
    if (count % 2 == 1) {
        agg->median = sizes[count / 2];
    } else {
        agg->median = (sizes[count / 2 - 1] + sizes[count / 2]) / 2;
    }
    agg->largest = sizes[count - 1];
    agg->smallest = sizes[0];
    for (int i = 0; i < st->count; i += 1) {
        if (sizes[i] > agg->mean * 2) {
            agg->outliers += 1;
        }
    }
}

void print_aggregate(State *st) {
    Aggregate agg;
    summarize(st, &agg);
    printf("OK %lld %lld %lld %lld %lld %lld %lld\n", agg.count, agg.total, agg.mean,
           agg.median, agg.largest, agg.smallest, agg.outliers);
}
