#include "app.h"

int clamp_ll(long long value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return (int)value;
}

long long div_trunc(long long numerator, long long denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

int luma(int r, int g, int b) {
    return (int)((299LL * r + 587LL * g + 114LL * b) / 1000);
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void stats_compute(const Image *image, Stats *stats) {
    stats->n = (long long)image->w * image->h;
    stats->sum_r = 0;
    stats->sum_g = 0;
    stats->sum_b = 0;
    long long sum_l = 0;
    stats->min_l = 255;
    stats->max_l = 0;
    stats->check = 0;
    int *values = (int *)malloc((size_t)stats->n * sizeof(int));
    size_t used = 0;
    for (int pos = 0; pos < image->w * image->h * 3; pos += 3) {
        int r = image->pix[pos];
        int g = image->pix[pos + 1];
        int b = image->pix[pos + 2];
        int value = luma(r, g, b);
        stats->sum_r += r;
        stats->sum_g += g;
        stats->sum_b += b;
        sum_l += value;
        stats->check += (long long)r + (long long)g * 256 + (long long)b * 65536;
        if (values != NULL) {
            values[used] = value;
            used += 1;
        }
        if (value < stats->min_l) {
            stats->min_l = value;
        }
        if (value > stats->max_l) {
            stats->max_l = value;
        }
    }
    if (values != NULL) {
        qsort(values, used, sizeof(int), compare_ints);
    }
    if (stats->n % 2 == 1) {
        stats->med_l = values != NULL ? values[stats->n / 2] : 0;
    } else {
        long long high = stats->n / 2;
        stats->med_l = values != NULL ? (values[high - 1] + values[high]) / 2 : 0;
    }
    stats->avg_r = (int)(stats->sum_r / stats->n);
    stats->avg_g = (int)(stats->sum_g / stats->n);
    stats->avg_b = (int)(stats->sum_b / stats->n);
    stats->avg_l = (int)(sum_l / stats->n);
    free(values);
}

void histogram_counts(const Image *image, int bins[8]) {
    for (int index = 0; index < 8; index += 1) {
        bins[index] = 0;
    }
    for (int pos = 0; pos < image->w * image->h * 3; pos += 3) {
        int value = luma(image->pix[pos], image->pix[pos + 1], image->pix[pos + 2]);
        bins[value / 32] += 1;
    }
}
