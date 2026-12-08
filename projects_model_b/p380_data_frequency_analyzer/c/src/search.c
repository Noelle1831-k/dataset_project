#include "common.h"

static int cmp_value(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int cmp_row(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->count != b->count) {
        return a->count > b->count ? -1 : 1;
    }
    if (a->value < b->value) {
        return -1;
    }
    if (a->value > b->value) {
        return 1;
    }
    return 0;
}

size_t srch_frequency(const DomDataset *dataset, Row *rows, size_t capacity) {
    if (dataset->count == 0 || capacity == 0) {
        return 0;
    }
    int64_t *sorted = (int64_t *)malloc(dataset->count * sizeof(int64_t));
    if (sorted == NULL) {
        return 0;
    }
    memcpy(sorted, dataset->values, dataset->count * sizeof(int64_t));
    qsort(sorted, dataset->count, sizeof(int64_t), cmp_value);
    size_t used = 0;
    for (size_t index = 0; index < dataset->count; index += 1) {
        if (used > 0 && rows[used - 1].value == sorted[index]) {
            rows[used - 1].count += 1;
        } else if (used < capacity) {
            rows[used].value = sorted[index];
            rows[used].count = 1;
            used += 1;
        }
    }
    free(sorted);
    qsort(rows, used, sizeof(Row), cmp_row);
    return used;
}

size_t srch_leaderboard(const DomDataset *dataset, Row *rows, size_t capacity,
                        size_t limit) {
    size_t used = srch_frequency(dataset, rows, capacity);
    if (used > limit) {
        used = limit;
    }
    return used;
}

Scan srch_range(const DomDataset *dataset, int64_t low, int64_t high) {
    Scan scan;
    scan.inside = 0;
    scan.below = 0;
    scan.above = 0;
    for (size_t index = 0; index < dataset->count; index += 1) {
        int64_t value = dataset->values[index];
        if (value < low) {
            scan.below += 1;
        } else if (value > high) {
            scan.above += 1;
        } else {
            scan.inside += 1;
        }
    }
    return scan;
}

void srch_extremes(const DomDataset *dataset, int64_t *smallest, int64_t *largest) {
    int64_t low = dataset->values[0];
    int64_t high = dataset->values[0];
    for (size_t index = 0; index < dataset->count; index += 1) {
        int64_t value = dataset->values[index];
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    *smallest = low;
    *largest = high;
}
