#include "common.h"

static int int_cmp(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

EvalData met_eval(const Registry *reg) {
    int colors[MAX_BLOCKS], sizes[MAX_BLOCKS];
    int counts[4];
    reg_color_counts(reg, counts);
    int groups = reg_components(reg, colors, sizes, MAX_BLOCKS);
    int complete = 0, growth = 0;
    for (int i = 0; i < groups && i < MAX_BLOCKS; i++) {
        growth += sizes[i] - 1;
        if (sizes[i] >= 2 && counts[colors[i]] == sizes[i]) complete++;
    }
    EvalData data;
    data.blocks = reg->nblocks;
    data.links = reg->nlinks;
    data.groups = groups;
    data.complete = complete;
    data.score = (int64_t)reg->nlinks * 10 + (int64_t)growth * 5 + (int64_t)complete * 25;
    return data;
}

StatsData met_rollup(const Registry *reg) {
    int values[MAX_BLOCKS], count = 0;
    int counts[4];
    int colors[MAX_BLOCKS], sizes[MAX_BLOCKS];
    reg_degrees(reg, values, &count);
    qsort(values, (size_t)count, sizeof(int), int_cmp);
    int total = 0;
    for (int i = 0; i < count; i++) total += values[i];
    int mean_bp = count > 0 ? (int)(((int64_t)total * 10000) / count) : 0;
    int outliers = 0;
    for (int i = 0; i < count; i++) {
        if ((int64_t)values[i] * 10000 > (int64_t)mean_bp * 2) outliers++;
    }
    reg_color_counts(reg, counts);
    int color_count = 0;
    for (int i = 0; i < 4; i++) if (counts[i] > 0) color_count++;
    int groups = reg_components(reg, colors, sizes, MAX_BLOCKS);
    StatsData data;
    data.blocks = count;
    data.links = reg->nlinks;
    data.degree_sum = total;
    data.mean_bp = mean_bp;
    data.median = count > 0 ? values[(count - 1) / 2] : 0;
    data.maximum = count > 0 ? values[count - 1] : 0;
    data.colors = color_count;
    data.groups = groups;
    data.outliers = outliers;
    return data;
}

void met_render_eval(const EvalData *data, char *out, size_t cap) {
    snprintf(out, cap,
             "OK EVAL blocks=%d links=%d groups=%d complete=%d score=%" PRId64,
             data->blocks, data->links, data->groups, data->complete, data->score);
}

void met_render_stats(const StatsData *data, char *out, size_t cap) {
    snprintf(out, cap,
             "OK QUERY STATS blocks=%d links=%d degree_sum=%d mean_bp=%d "
             "median=%d max=%d colors=%d groups=%d outliers=%d",
             data->blocks, data->links, data->degree_sum, data->mean_bp,
             data->median, data->maximum, data->colors, data->groups, data->outliers);
}
