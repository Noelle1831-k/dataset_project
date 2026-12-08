#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int compare_rank(const void *left, const void *right) {
    const ColorRank *a = (const ColorRank *)left;
    const ColorRank *b = (const ColorRank *)right;
    if (a->count != b->count) {
        return a->count > b->count ? -1 : 1;
    }
    if (a->color < b->color) {
        return -1;
    }
    return a->color > b->color ? 1 : 0;
}

int srch_select_color(const Registry *reg, int color, int *rows, int *cols,
                      int capacity) {
    return reg_cells_for_color(reg, color, rows, cols, capacity);
}

void srch_rank_counts(const int64_t *counts, int count, ColorRank *ranking) {
    for (int color = 0; color < count; color++) {
        ranking[color].color = color;
        ranking[color].count = counts[color];
    }
    qsort(ranking, (size_t)count, sizeof(ColorRank), compare_rank);
}

void srch_format_ranking(const ColorRank *ranking, int count, int limit,
                         char *out, size_t capacity) {
    size_t used = 0;
    out[0] = '\0';
    int chosen = count < limit ? count : limit;
    for (int index = 0; index < chosen; index++) {
        int written = snprintf(out + used, capacity - used,
                               "%s%d:%" PRId64, index == 0 ? "" : ",",
                               ranking[index].color, ranking[index].count);
        if (written < 0 || (size_t)written >= capacity - used) {
            break;
        }
        used += (size_t)written;
    }
}

int64_t srch_percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[8];
    int copy_count = count > 8 ? 8 : count;
    for (int index = 0; index < copy_count; index++) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)copy_count, sizeof(int64_t), compare_i64);
    int index = ((copy_count - 1) * percent) / 100;
    return ordered[index];
}

int64_t srch_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[8];
    int copy_count = count > 8 ? 8 : count;
    for (int index = 0; index < copy_count; index++) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)copy_count, sizeof(int64_t), compare_i64);
    int middle = copy_count / 2;
    if (copy_count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}
