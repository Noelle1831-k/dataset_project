#include "app.h"

int pending_count(const Store *store) {
    int total = 0;
    int color;
    for (color = 1; color <= MAX_COLOR; color += 1) {
        if (store_anchor_count(store, color) == 2 &&
            !store_has_link(store, color)) {
            total += 1;
        }
    }
    return total;
}

int link_component(const Store *store) {
    int total = 0;
    int color;
    for (color = 1; color <= MAX_COLOR; color += 1) {
        int length = store_link_len(store, color);
        if (length > 0) {
            total += 100 + 10 * (length - 2);
        }
    }
    return total;
}

int compute_score(const Store *store) {
    int comp = link_component(store);
    int pending = pending_count(store);
    int total = comp - 15 * pending;
    int covered = store_covered(store);
    if (covered == store->rows * store->cols && pending == 0 && comp > 0) {
        total += 250;
    }
    return total;
}

void format_stats(const Store *store, char out[], size_t cap) {
    int links = 0;
    int longest = 0;
    int sumlen = 0;
    int color;
    for (color = 1; color <= MAX_COLOR; color += 1) {
        int length = store_link_len(store, color);
        if (length > 0) {
            links += 1;
            sumlen += length;
            if (length > longest) {
                longest = length;
            }
        }
    }
    int covered = store_covered(store);
    int total = store->rows * store->cols;
    int basis = covered * 10000 / total;
    int meanlen = links > 0 ? sumlen / links : 0;
    int pending = pending_count(store);
    char top[64];
    format_top(store, 3, top, sizeof(top));
    snprintf(out, cap,
             "STATS links=%d anchors=%d covered=%d total=%d coverage_bp=%d "
             "longest=%d meanlen=%d pending=%d top=%s",
             links, store->anchor_count, covered, total, basis, longest,
             meanlen, pending, top);
}
