#include "common.h"

static bool srch_before(const Image *left, const Image *right,
                        const char *metric, const char *order) {
    const int64_t left_value = met_metric(left, metric);
    const int64_t right_value = met_metric(right, metric);
    if (left_value != right_value) {
        if (strcmp(order, "desc") == 0) {
            return left_value > right_value;
        }
        return left_value < right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

static void srch_sort(Image **items, size_t count, const char *metric,
                      const char *order) {
    for (size_t index = 1; index < count; index++) {
        size_t cursor = index;
        while (cursor > 0 && srch_before(items[cursor], items[cursor - 1],
                                         metric, order)) {
            Image *swap = items[cursor];
            items[cursor] = items[cursor - 1];
            items[cursor - 1] = swap;
            cursor--;
        }
    }
}

size_t srch_rank(Registry *registry, const char *metric, const char *order,
                 int top, int min_width, int max_width, Image **out, int cap) {
    const size_t total = reg_count(registry);
    Image **all = (Image **)malloc(total * sizeof(Image *));
    if (all == NULL) {
        return 0;
    }
    const size_t collected = reg_collect(registry, all, (int)total);
    size_t count = 0;
    for (size_t index = 0; index < collected && (int)count < cap; index++) {
        if (all[index]->w >= min_width && all[index]->w <= max_width) {
            out[count++] = all[index];
        }
    }
    srch_sort(out, count, metric, order);
    if ((int)count > top) {
        count = (size_t)top;
    }
    free(all);
    return count;
}
