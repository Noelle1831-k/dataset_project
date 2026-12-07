#include "app.h"

long long trunc_div(long long numer, long long denom) {
    if (denom <= 0) {
        return 0;
    }
    if (numer >= 0) {
        return numer / denom;
    }
    return -((-numer) / denom);
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

void sort_values(int *values, int count) {
    if (count > 1) {
        qsort(values, (size_t)count, sizeof(int), compare_ints);
    }
}

int median_of(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    long long sum = (long long)values[mid - 1] + (long long)values[mid];
    return (int)trunc_div(sum, 2);
}

int percentile_at(const int *values, int count, int percent) {
    if (count == 0) {
        return 0;
    }
    long long span = (long long)(count - 1) * (long long)percent;
    long long index = span / 100;
    if (index < 0) {
        index = 0;
    }
    if (index > (long long)(count - 1)) {
        index = (long long)(count - 1);
    }
    return values[(int)index];
}

long long score_of(long long deviation, int denominator) {
    int base = denominator > 0 ? denominator : 1;
    return (deviation * 1000LL) / (long long)base;
}

int compare_anomalies(const void *left, const void *right) {
    const Anomaly *a = (const Anomaly *)left;
    const Anomaly *b = (const Anomaly *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_anomalies(Anomaly *list, int count, int limit) {
    if (count > 1) {
        qsort(list, (size_t)count, sizeof(Anomaly), compare_anomalies);
    }
    if (limit < 0) {
        return 0;
    }
    if (limit < count) {
        return limit;
    }
    return count;
}
