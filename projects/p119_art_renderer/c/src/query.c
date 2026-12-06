#include "app.h"

void scan_layer(const Layer *layer, Metrics *metrics) {
    int count = layer->w * layer->h;
    int index = 0;
    metrics->count = count;
    if (count == 0) {
        metrics->low = 0;
        metrics->high = 0;
        metrics->total = 0;
        metrics->ink = 0;
        return;
    }
    metrics->low = layer->pixels[0];
    metrics->high = layer->pixels[0];
    metrics->total = 0;
    metrics->ink = 0;
    for (index = 0; index < count; index += 1) {
        int value = layer->pixels[index];
        if (value < metrics->low) {
            metrics->low = value;
        } else if (value > metrics->high) {
            metrics->high = value;
        }
        metrics->total += value;
        if (value > INK_LEVEL) {
            metrics->ink += 1;
        }
    }
}

void sorted_values(const Layer *layer, int *values) {
    int count = layer->w * layer->h;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        values[index] = layer->pixels[index];
    }
    for (index = 1; index < count; index += 1) {
        int value = values[index];
        int position = index - 1;
        while (position >= 0 && values[position] > value) {
            values[position + 1] = values[position];
            position -= 1;
        }
        values[position + 1] = value;
    }
}

int ink_bps(const Metrics *metrics) {
    if (metrics->count == 0) {
        return 0;
    }
    return metrics->ink * 10000 / metrics->count;
}

void layer_header(const Layer *layer, char *buf, size_t cap) {
    snprintf(buf, cap, "LAYER %s %d %d %s", layer->lid, layer->w, layer->h, layer->palette);
}
