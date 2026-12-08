#include "common.h"

static int met_int_compare(const void *left, const void *right) {
    const int a = *(const int *)left;
    const int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_compute(const Image *image, Stats *stats) {
    const size_t count = (size_t)image->w * (size_t)image->h;
    int *values = (int *)malloc(count * sizeof(int));
    stats->n = (int64_t)count;
    stats->checksum = dom_checksum(image);
    if (values == NULL) {
        return;
    }
    int64_t sum = 0;
    for (size_t index = 0; index < count; index++) {
        values[index] = (int)image->px[index];
        sum += values[index];
    }
    qsort(values, count, sizeof(int), met_int_compare);
    const int64_t p90_index = (90 * (int64_t)count + 99) / 100 - 1;
    size_t p90 = (size_t)p90_index;
    if (p90 >= count) {
        p90 = count - 1;
    }
    stats->min_value = values[0];
    stats->max_value = values[count - 1];
    stats->mean = sum / (int64_t)count;
    stats->median = values[(count - 1) / 2];
    stats->p90 = values[p90];
    free(values);
}

int64_t met_metric(const Image *image, const char *name) {
    if (strcmp(name, "checksum") == 0) {
        return dom_checksum(image);
    }
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    met_compute(image, &stats);
    if (strcmp(name, "min") == 0) {
        return stats.min_value;
    }
    if (strcmp(name, "max") == 0) {
        return stats.max_value;
    }
    return stats.mean;
}

void met_histogram(const Image *image, int bins[8]) {
    for (int index = 0; index < 8; index++) {
        bins[index] = 0;
    }
    const size_t total = (size_t)image->w * (size_t)image->h;
    for (size_t index = 0; index < total; index++) {
        int value = (int)image->px[index];
        int bin = value / 32;
        if (bin > 7) {
            bin = 7;
        }
        bins[bin]++;
    }
}

void met_format_inspect(const Image *image, char *out, size_t cap) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    met_compute(image, &stats);
    int bins[8];
    met_histogram(image, bins);
    char hist[96];
    size_t position = 0;
    for (int index = 0; index < 8; index++) {
        int written = snprintf(hist + position, sizeof(hist) - position,
                               index == 0 ? "%d" : ",%d", bins[index]);
        position += (size_t)written;
    }
    snprintf(out, cap, "OK INSPECT %s %d %d %" PRId64 " %d %d %" PRId64
             " %d %d %" PRId64 " %s", image->id, image->w, image->h, stats.n,
             stats.min_value, stats.max_value, stats.mean, stats.median,
             stats.p90, stats.checksum, hist);
}

void met_format_row(int rank, const Image *image, const char *metric,
                    char *out, size_t cap) {
    snprintf(out, cap, "ROW %d %s %" PRId64, rank, image->id,
             met_metric(image, metric));
}
