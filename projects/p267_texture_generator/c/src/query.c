#include "app.h"

static int int_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Stats layer_stats(const Layer *layer) {
    Totals summary = totals(layer);
    Stats result;
    result.low = summary.low;
    result.high = summary.high;
    result.total = summary.total;
    size_t count = (size_t)layer->w * (size_t)layer->h;
    int *ordered = (int *)malloc(count * sizeof(int));
    if (ordered != NULL) {
        memcpy(ordered, layer->pixels, count * sizeof(int));
        qsort(ordered, count, sizeof(int), int_compare);
        result.median = ordered[(count - 1) / 2];
        free(ordered);
    } else {
        result.median = 0;
    }
    result.mean = (int)(summary.total / (long long)count);
    result.distinct = distinct_count(layer);
    result.sum = checksum(layer);
    return result;
}

Histogram layer_histogram(const Layer *layer) {
    Histogram result;
    for (int i = 0; i < BUCKETS; ++i) {
        result.counts[i] = 0;
    }
    size_t count = (size_t)layer->w * (size_t)layer->h;
    for (size_t i = 0; i < count; ++i) {
        int index = layer->pixels[i] * BUCKETS / 256;
        if (index >= BUCKETS) {
            index = BUCKETS - 1;
        }
        result.counts[index] += 1;
    }
    return result;
}

void stats_line(const Layer *layer, char *out) {
    Stats stats = layer_stats(layer);
    char field[48];
    set_ok(out, "STATS");
    append_field(out, layer->id);
    snprintf(field, sizeof(field), "%d", stats.low);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", stats.high);
    append_field(out, field);
    snprintf(field, sizeof(field), "%lld", stats.total);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", stats.mean);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", stats.median);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", stats.distinct);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", stats.sum);
    append_field(out, field);
}

void hist_line(const Layer *layer, char *out) {
    Histogram histogram = layer_histogram(layer);
    char field[48];
    set_ok(out, "HIST");
    append_field(out, layer->id);
    for (int i = 0; i < BUCKETS; ++i) {
        snprintf(field, sizeof(field), "%d", histogram.counts[i]);
        append_field(out, field);
    }
}
