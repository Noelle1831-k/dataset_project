#include "app.h"

long long mean_value(long long total, int count) {
    if (count == 0) {
        return 0;
    }
    return trunc_div(total, (long long)count);
}

long long spread_value(const Store *store) {
    if (store_size(store) == 0) {
        return 0;
    }
    return store_maximum(store) - store_minimum(store);
}

int positive_count(const Store *store) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->items[i].value > 0) {
            count += 1;
        }
    }
    return count;
}

void summary_line(const Store *store, char *out, size_t out_cap) {
    if (store_size(store) == 0) {
        snprintf(out, out_cap, "empty");
        return;
    }
    snprintf(out, out_cap, "n=%d positive=%d spread=%lld", store_size(store), positive_count(store), spread_value(store));
}

void cmd_stats(const Store *store, char *out, size_t out_cap) {
    int count = store_size(store);
    if (count == 0) {
        snprintf(out, out_cap, "ERR EMPTY");
        return;
    }
    long long total = store_total(store);
    long long minimum = store_minimum(store);
    long long maximum = store_maximum(store);
    long long mean = mean_value(total, count);
    snprintf(out, out_cap, "STATS count=%d sum=%lld min=%lld max=%lld mean=%lld", count, total, minimum, maximum, mean);
}
