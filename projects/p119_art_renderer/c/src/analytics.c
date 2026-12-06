#include "app.h"

void out_reset(OutBuf *out) {
    out->count = 0;
    out->lines[0][0] = '\0';
}

void out_add(OutBuf *out, const char *text) {
    int slot = 0;
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    slot = out->count;
    strncpy(out->lines[slot], text, MAX_LINE_LEN - 1);
    out->lines[slot][MAX_LINE_LEN - 1] = '\0';
    out->count += 1;
}

void out_addf(OutBuf *out, const char *fmt, ...) {
    char buffer[MAX_LINE_LEN];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    out_add(out, buffer);
}

void out_err(OutBuf *out, const char *code) {
    out_addf(out, "ERR %s", code);
}

int median_of(const int *values, int size) {
    int middle = 0;
    if (size <= 0) {
        return 0;
    }
    middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int variance_of(const int *values, int size, int mean) {
    int total = 0;
    int index = 0;
    if (size <= 0) {
        return 0;
    }
    for (index = 0; index < size; index += 1) {
        int diff = values[index] - mean;
        total += diff * diff;
    }
    return total / size;
}

void handle_stats(Store *store, char *args[], int argc, OutBuf *out) {
    int values[MAX_PIXELS];
    char header[MAX_LINE_LEN];
    Metrics metrics;
    Layer *layer = NULL;
    int mean = 0;
    if (argc != 1) {
        out_err(out, "ARGS");
        return;
    }
    layer = store_find(store, args[0]);
    if (layer == NULL) {
        out_err(out, "ID");
        return;
    }
    scan_layer(layer, &metrics);
    if (metrics.count == 0) {
        out_err(out, "RANGE");
        return;
    }
    sorted_values(layer, values);
    mean = metrics.total / metrics.count;
    layer_header(layer, header, sizeof(header));
    out_add(out, header);
    out_addf(out, "STATS %s cnt %d min %d max %d mean %d med %d var %d ink %d score %d",
             layer->lid, metrics.count, metrics.low, metrics.high, mean,
             median_of(values, metrics.count), variance_of(values, metrics.count, mean),
             ink_bps(&metrics), compute_score(layer, &metrics));
}
