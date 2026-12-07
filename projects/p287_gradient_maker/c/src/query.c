#include "app.h"

int match_filter(const Gradient *g, const char *flt) {
    if (strcmp(flt, "all") == 0) {
        return 1;
    }
    if (strcmp(flt, "linear") == 0) {
        return g->type == 0;
    }
    if (strcmp(flt, "radial") == 0) {
        return g->type == 1;
    }
    if (strcmp(flt, "dark") == 0) {
        return mean_lum(g) < DARK_LIMIT;
    }
    return mean_lum(g) >= DARK_LIMIT;
}

int candidate_indices(const Store *store, const char *flt, int *out) {
    int n = 0;
    int i = 0;
    while (i < store->count) {
        if (match_filter(&store->items[i], flt)) {
            out[n] = i;
            n += 1;
        }
        i += 1;
    }
    return n;
}

int coverage_index(const Stop *stops, int n, int pos) {
    int idx = 0;
    int i;
    for (i = 0; i < n; i += 1) {
        if (stops[i].pos <= pos) {
            idx = i;
        } else {
            break;
        }
    }
    return idx;
}

int filtered_stop_total(const Store *store, const char *flt) {
    int total = 0;
    int i;
    int n = 0;
    int idxs[MAX_GRADIENTS];
    n = candidate_indices(store, flt, idxs);
    for (i = 0; i < n; i += 1) {
        total += store->items[idxs[i]].stop_count;
    }
    return total;
}
