#include "app.h"

static bool neighbor_before(const Neighbor *left, const Neighbor *right) {
    if (left->distance != right->distance) {
        return left->distance < right->distance;
    }
    return strcmp(left->sample_id, right->sample_id) < 0;
}

static bool metric_before(const ClassMetric *left, const ClassMetric *right) {
    if (left->precision != right->precision) {
        return left->precision > right->precision;
    }
    if (left->support != right->support) {
        return left->support > right->support;
    }
    return left->label < right->label;
}

void rank_nearest(NeighborList *neighbors, int limit) {
    for (int i = 1; i < neighbors->count; i += 1) {
        Neighbor key = neighbors->items[i];
        int j = i - 1;
        while (j >= 0 && neighbor_before(&key, &neighbors->items[j])) {
            neighbors->items[j + 1] = neighbors->items[j];
            j -= 1;
        }
        neighbors->items[j + 1] = key;
    }
    if (limit <= 0) {
        neighbors->count = 0;
    } else if (limit < neighbors->count) {
        neighbors->count = limit;
    }
}

void rank_metrics(MetricList *metrics) {
    for (int i = 1; i < metrics->count; i += 1) {
        ClassMetric key = metrics->items[i];
        int j = i - 1;
        while (j >= 0 && metric_before(&key, &metrics->items[j])) {
            metrics->items[j + 1] = metrics->items[j];
            j -= 1;
        }
        metrics->items[j + 1] = key;
    }
}
