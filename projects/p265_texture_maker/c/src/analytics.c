#include "app.h"

int integer_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int palette_spread(const Canvas *canvas) {
    int counts[256];
    color_counts(canvas, counts);
    int distinct = 0;
    for (int value = 0; value < 256; value += 1) {
        if (counts[value] > 0) {
            distinct += 1;
        }
    }
    return distinct;
}

void stats_report(const Canvas *canvas, char *out, int cap) {
    if (canvas == NULL || canvas->grid == NULL) {
        snprintf(out, (size_t)cap, "ERR NO_CANVAS");
        return;
    }
    int total = 0;
    int pixels = canvas_pixels(canvas);
    for (int i = 0; i < pixels; i += 1) {
        total += canvas->grid[i];
    }
    int distinct = palette_spread(canvas);
    int seam_h = 0;
    int seam_v = 0;
    seam_metrics(canvas, &seam_h, &seam_v);
    snprintf(out, (size_t)cap, "STATS %d %d %d %d %d %d %d", canvas->width,
             canvas->height, total, integer_mean(total, pixels), distinct, seam_h, seam_v);
}

void region_report(const Canvas *canvas, const Region *region, char *out, int cap) {
    int low = 0;
    int high = 0;
    int total = 0;
    int count = 0;
    if (!range_stat(canvas, region, &low, &high, &total, &count)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    snprintf(out, (size_t)cap, "STAT %d %d %d %d %d", low, high,
             integer_mean(total, count), total, count);
}
