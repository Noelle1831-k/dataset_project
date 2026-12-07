#include "app.h"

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

void analytics_summary(const Store *store, char *out, size_t capacity) {
    long long detected = 0;
    long long quarantined = 0;
    long long removed = 0;
    int severities[MAX_THREATS];
    int severity_count = 0;
    long long byte_total = 0;
    long long severity_total = 0;
    long long maximum = 0;
    long long risk = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Threat *threat = &store->records[i];
        if (threat->status == STATUS_DETECTED) {
            detected += 1;
        } else if (threat->status == STATUS_QUARANTINED) {
            quarantined += 1;
        } else if (threat->status == STATUS_REMOVED) {
            removed += 1;
        }
        if (threat->status == STATUS_REMOVED) {
            continue;
        }
        byte_total += threat->size;
        severity_total += threat->severity;
        if (threat->severity > maximum) {
            maximum = threat->severity;
        }
        risk += (long long)threat->severity * 1000000LL;
        severities[severity_count] = threat->severity;
        severity_count += 1;
    }
    risk += byte_total;
    long long mean = 0;
    int median = 0;
    if (severity_count > 0) {
        mean = severity_total / severity_count;
        qsort(severities, (size_t)severity_count, sizeof(int), compare_ints);
        median = severities[(severity_count - 1) / 2];
    }
    snprintf(out, capacity,
             "STATS total=%d active=%d detected=%lld quarantined=%lld removed=%lld bytes=%lld "
             "mean=%lld median=%d max=%lld risk=%lld",
             store->count, severity_count, detected, quarantined, removed, byte_total,
             mean, median, maximum, risk);
}
