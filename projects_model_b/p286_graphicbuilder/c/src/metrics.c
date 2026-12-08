#include "common.h"

static int area_order(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) { return -1; }
    if (a > b) { return 1; }
    return 0;
}

void met_evaluate(const Registry *reg, MetStats *stats)
{
    int64_t areas[MAX_SHAPES];
    int index;
    memset(stats, 0, sizeof(*stats));
    stats->count = (int64_t)reg->count;
    for (index = 0; index < reg->count; ++index) {
        areas[index] = dom_area(&reg->items[index]);
        stats->total_area += areas[index];
        stats->total_fill += reg->items[index].fill;
    }
    if (stats->count == 0) { return; }
    qsort(areas, (size_t)reg->count, sizeof(int64_t), area_order);
    stats->mean_area = stats->total_area / stats->count;
    stats->median_area = areas[(stats->count - 1) / 2];
    stats->max_area = areas[stats->count - 1];
    stats->min_area = areas[0];
}

void met_report(const Registry *reg, char *out, size_t capacity)
{
    MetStats stats;
    met_evaluate(reg, &stats);
    snprintf(out, capacity,
             "REPORT count=%" PRId64 " total_area=%" PRId64
             " mean_area=%" PRId64 " median_area=%" PRId64
             " max_area=%" PRId64 " min_area=%" PRId64
             " total_fill=%" PRId64,
             stats.count, stats.total_area, stats.mean_area,
             stats.median_area, stats.max_area, stats.min_area,
             stats.total_fill);
}
