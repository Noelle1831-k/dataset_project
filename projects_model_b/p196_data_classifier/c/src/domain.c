#include "common.h"

Sample dom_make_sample(const char *ident, const char *label, int64_t x, int64_t y) {
    Sample sample;
    memset(&sample, 0, sizeof(sample));
    memcpy(sample.ident, ident, strlen(ident));
    memcpy(sample.label, label, strlen(label));
    sample.x = x;
    sample.y = y;
    return sample;
}

int64_t dom_trunc_div(int64_t total, int64_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t divisor = count < 0 ? -count : count;
    int64_t magnitude = (total < 0 ? -total : total) / divisor;
    return total >= 0 ? magnitude : -magnitude;
}

ClassCentroid dom_centroid_of(const Sample *samples, size_t count) {
    ClassCentroid centroid;
    memset(&centroid, 0, sizeof(centroid));
    if (count == 0) {
        return centroid;
    }
    int64_t sum_x = 0;
    int64_t sum_y = 0;
    for (size_t i = 0; i < count; i++) {
        sum_x += samples[i].x;
        sum_y += samples[i].y;
    }
    centroid.x = dom_trunc_div(sum_x, (int64_t)count);
    centroid.y = dom_trunc_div(sum_y, (int64_t)count);
    return centroid;
}

int64_t dom_squared_distance(int64_t x1, int64_t y1, int64_t x2, int64_t y2) {
    int64_t dx = x1 - x2;
    int64_t dy = y1 - y2;
    return dx * dx + dy * dy;
}
