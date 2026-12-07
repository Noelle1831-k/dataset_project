#include "app.h"

int count_units(Store *store) {
    int total = 0;
    int i = 0;
    while (i < store->count) {
        total += 1;
        i += 1;
    }
    return total;
}

void factor_span(Store *store, long long *low, long long *high) {
    unit_extremes(store->units, store->count, low, high);
}

void format_stats(char *out, size_t cap, Store *store, UnitHistory *hist) {
    long long low = 0;
    long long high = 0;
    factor_span(store, &low, &high);
    snprintf(out, cap,
             "OK units=%d convs=%d undone=%d dims=%d minf=%lld maxf=%lld",
             count_units(store), hist->conv_count, hist->undone,
             store_dim_count(store), low, high);
}

void format_dim_report(char *out, size_t cap, Store *store) {
    int hits = 0;
    int d = 0;
    while (d < 5) {
        int i = 0;
        int total = 0;
        while (i < store->count) {
            if (strcmp(store->units[i].dim, DIM_SORTED[d]) == 0) {
                total += 1;
            }
            i += 1;
        }
        if (total > 0) {
            hits += 1;
        }
        d += 1;
    }
    snprintf(out, cap, "OK %d", hits);
    d = 0;
    while (d < 5) {
        int i = 0;
        int total = 0;
        while (i < store->count) {
            if (strcmp(store->units[i].dim, DIM_SORTED[d]) == 0) {
                total += 1;
            }
            i += 1;
        }
        if (total > 0) {
            buf_append(out, cap, " %s:%d", DIM_SORTED[d], total);
        }
        d += 1;
    }
}
