#include "app.h"

void compute_totals(const Registry *store, long long totals[5]) {
    long long allow = 0;
    long long block = 0;
    long long hits = 0;
    long long denied = 0;
    long long nbytes = 0;
    int index = 0;
    while (index < store->count) {
        const Port *item = &store->ports[index];
        if (strcmp(item->action, "ALLOW") == 0) {
            allow += 1;
        } else {
            block += 1;
        }
        hits += item->hits;
        denied += item->denied;
        nbytes += item->bytes;
        index += 1;
    }
    totals[0] = allow;
    totals[1] = block;
    totals[2] = hits;
    totals[3] = denied;
    totals[4] = nbytes;
}

long long mean_score(const Registry *store) {
    if (store->count == 0) {
        return 0;
    }
    long long total = 0;
    int index = 0;
    while (index < store->count) {
        total += store->ports[index].score;
        index += 1;
    }
    return total / (long long)store->count;
}

long long median_score(const Registry *store) {
    long long scores[SP_MAX_PORTS];
    int index = 0;
    while (index < store->count) {
        scores[index] = store->ports[index].score;
        index += 1;
    }
    int size = store->count;
    int left = 0;
    int right = size - 1;
    while (left < right) {
        int scan = left;
        while (scan < right) {
            if (scores[scan] > scores[scan + 1]) {
                long long hold = scores[scan];
                scores[scan] = scores[scan + 1];
                scores[scan + 1] = hold;
            }
            scan += 1;
        }
        right -= 1;
    }
    if (size == 0) {
        return 0;
    }
    int mid = size / 2;
    if (size % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

int outlier_count(const Registry *store, long long mean) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        long long diff = store->ports[index].score - mean;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff * SP_OUTLIER_SLOPE > mean * SP_OUTLIER_BASE) {
            count += 1;
        }
        index += 1;
    }
    return count;
}

void stats(const Registry *store, Response *response) {
    long long totals[5];
    compute_totals(store, totals);
    long long mean = mean_score(store);
    long long median = median_score(store);
    int outliers = outlier_count(store, mean);
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line),
             "STATS %d %lld %lld %lld %lld %lld %lld %lld %d", store->count,
             totals[0], totals[1], totals[2], totals[3], totals[4], mean,
             median, outliers);
    response_push(response, line);
}
