#include "common.h"

bool srch_compare_value(int64_t value, const char *op, int64_t threshold) {
    if (strcmp(op, "LT") == 0) {
        return value < threshold;
    }
    if (strcmp(op, "LE") == 0) {
        return value <= threshold;
    }
    if (strcmp(op, "EQ") == 0) {
        return value == threshold;
    }
    if (strcmp(op, "NE") == 0) {
        return value != threshold;
    }
    if (strcmp(op, "GE") == 0) {
        return value >= threshold;
    }
    return value > threshold;
}

static int srch_ascending(const void *left, const void *right) {
    const Observation *a = (const Observation *)left;
    const Observation *b = (const Observation *)right;
    if (a->value < b->value) {
        return -1;
    }
    if (a->value > b->value) {
        return 1;
    }
    return strcmp(a->key, b->key);
}

static int srch_descending(const void *left, const void *right) {
    const Observation *a = (const Observation *)left;
    const Observation *b = (const Observation *)right;
    if (a->value > b->value) {
        return -1;
    }
    if (a->value < b->value) {
        return 1;
    }
    return strcmp(a->key, b->key);
}

int srch_filter(Dataset *dataset, const char *op, int64_t threshold,
                const char *tag, Observation *matches) {
    int count = 0;
    for (int i = 0; i < dataset->count; i += 1) {
        Observation *observation = &dataset->rows[i];
        if (tag != NULL && strcmp(observation->tag, tag) != 0) {
            continue;
        }
        if (srch_compare_value(observation->value, op, threshold)) {
            matches[count] = *observation;
            count += 1;
        }
    }
    qsort(matches, (size_t)count, sizeof(Observation), srch_ascending);
    return count;
}

int srch_top_values(Dataset *dataset, int limit, Observation *ordered) {
    int count = dataset->count;
    for (int i = 0; i < count; i += 1) {
        ordered[i] = dataset->rows[i];
    }
    qsort(ordered, (size_t)count, sizeof(Observation), srch_descending);
    if (count > limit) {
        return limit;
    }
    return count;
}
