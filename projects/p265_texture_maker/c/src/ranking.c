#include "app.h"

int color_counts(const Canvas *canvas, int *counts) {
    for (int i = 0; i < 256; i += 1) {
        counts[i] = 0;
    }
    int total = canvas_pixels(canvas);
    for (int i = 0; i < total; i += 1) {
        counts[canvas->grid[i]] += 1;
    }
    return total;
}

int comes_before(const RankPair *left, const RankPair *right) {
    if (left->count != right->count) {
        return left->count > right->count;
    }
    return left->value < right->value;
}

int top_pairs(const Canvas *canvas, int limit, RankPair *pairs, int cap) {
    int counts[256];
    color_counts(canvas, counts);
    int n = 0;
    for (int value = 0; value < 256; value += 1) {
        if (counts[value] > 0 && n < cap) {
            pairs[n].value = value;
            pairs[n].count = counts[value];
            n += 1;
        }
    }
    for (int i = 1; i < n; i += 1) {
        RankPair key = pairs[i];
        int j = i - 1;
        while (j >= 0 && !comes_before(&pairs[j], &key)) {
            pairs[j + 1] = pairs[j];
            j -= 1;
        }
        pairs[j + 1] = key;
    }
    if (limit >= 0 && limit < n) {
        n = limit;
    }
    return n;
}

void rank_report(const Canvas *canvas, int limit, char *out, int cap) {
    RankPair pairs[256];
    int n = top_pairs(canvas, limit, pairs, 256);
    int used = snprintf(out, (size_t)cap, "RANK %d", n);
    for (int i = 0; i < n; i += 1) {
        if (used >= cap) {
            break;
        }
        used += snprintf(out + used, (size_t)(cap - used), " %d %d",
                         pairs[i].value, pairs[i].count);
    }
}
