#include "common.h"

static int compare_int(const void *left, const void *right) {
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_render_ids(char *out, size_t cap, const char *const *ids, int count) {
    if (count == 0) {
        snprintf(out, cap, "-");
        return;
    }
    size_t used = 0;
    for (int index = 0; index < count && used < cap; ++index) {
        const int written = snprintf(out + used, cap - used, index == 0 ? "%s" : ",%s",
                                     ids[index]);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
}

int met_percentile_index(int size, int percent) {
    return (percent * size + 99) / 100 - 1;
}

void met_rollup(const Color *colors, int count, Metrics *metrics) {
    metrics->count = count;
    if (count == 0) {
        metrics->mean_sat = 0;
        metrics->median_light = 0;
        metrics->p90_vibrancy = 0;
        metrics->mean_contrast = 0;
        metrics->hue_span = 0;
        return;
    }
    int sat_total = 0;
    int contrast_total = 0;
    int lights[REG_CAP];
    int vibrancies[REG_CAP];
    int hues[REG_CAP];
    for (int index = 0; index < count; ++index) {
        sat_total += colors[index].sat;
        contrast_total += colors[index].contrast;
        lights[index] = colors[index].light;
        vibrancies[index] = dom_vibrancy(&colors[index]);
        hues[index] = colors[index].hue;
    }
    qsort(lights, (size_t)count, sizeof(int), compare_int);
    qsort(vibrancies, (size_t)count, sizeof(int), compare_int);
    qsort(hues, (size_t)count, sizeof(int), compare_int);
    const int middle = count / 2;
    metrics->mean_sat = sat_total / count;
    metrics->median_light = count % 2 == 1
        ? lights[middle]
        : (lights[middle - 1] + lights[middle]) / 2;
    metrics->p90_vibrancy = vibrancies[met_percentile_index(count, 90)];
    metrics->mean_contrast = contrast_total / count;
    metrics->hue_span = hues[count - 1] - hues[0];
}

void met_report(const Color *colors, int count, char *out, size_t cap) {
    Metrics metrics;
    met_rollup(colors, count, &metrics);
    snprintf(out, cap,
             "REPORT count=%d mean_sat=%d median_light=%d p90_vibrancy=%d "
             "mean_contrast=%d hue_span=%d",
             metrics.count, metrics.mean_sat, metrics.median_light,
             metrics.p90_vibrancy, metrics.mean_contrast, metrics.hue_span);
}
