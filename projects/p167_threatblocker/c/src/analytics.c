#include "app.h"

static int compare_int(const void *left, const void *right) {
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

long long median_hits(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    long long left = values[mid - 1];
    long long right = values[mid];
    return (left + right) / 2;
}

int enabled_rate_bp(int enabled, int count) {
    if (count <= 0) {
        return 0;
    }
    long long rate = (long long)enabled * 10000LL / count;
    return (int)rate;
}

void cmd_stats(Store *store, char *out, int cap) {
    int count = store->current.count;
    if (count == 0) {
        snprintf(out, (size_t)cap, "STATS 0 0 0 0 0 0");
        return;
    }
    int values[CAPACITY];
    long long total = 0;
    int maxsev = 0;
    int enabled = 0;
    int index = 0;
    while (index < count) {
        const Rule *rule = &store->current.rules[index];
        values[index] = rule->hits;
        total += rule->hits;
        if (rule->sev > maxsev) {
            maxsev = rule->sev;
        }
        if (rule->en) {
            enabled += 1;
        }
        index += 1;
    }
    long long mean = total / count;
    long long median = median_hits(values, count);
    int rate = enabled_rate_bp(enabled, count);
    snprintf(out, (size_t)cap, "STATS %d %lld %lld %lld %d %d",
             count, total, mean, median, maxsev, rate);
}
