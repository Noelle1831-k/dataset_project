#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_compute(const Track *track, Stats *stats) {
    int64_t ordered[32];
    int64_t count = (int64_t)track->bars;
    int64_t total = 0;
    int64_t squares = 0;
    int index = 0;
    for (index = 0; index < track->bars; ++index) {
        ordered[index] = track->values[index];
    }
    qsort(ordered, (size_t)track->bars, sizeof(int64_t), cmp_i64);
    for (index = 0; index < track->bars; ++index) {
        total += ordered[index];
        squares += ordered[index] * ordered[index];
    }
    stats->n = track->bars;
    stats->min_value = ordered[0];
    stats->max_value = ordered[track->bars - 1];
    stats->mean_x100 = total * 100 / count;
    if (count % 2 == 0) {
        stats->median_x2 = ordered[track->bars / 2 - 1] + ordered[track->bars / 2];
    } else {
        stats->median_x2 = ordered[track->bars / 2] * 2;
    }
    stats->variance_x100 = (count * squares - total * total) * 100 / (count * count);
    stats->peak = stats->max_value;
}

void met_format_report(const Track *track, const Stats *stats, char *output, size_t cap) {
    snprintf(output, cap,
             "REPORT id=%s n=%d min=%" PRId64 " max=%" PRId64
             " mean_x100=%" PRId64 " median_x2=%" PRId64
             " var_x100=%" PRId64 " peak=%" PRId64 " style=%s",
             track->id, stats->n, stats->min_value, stats->max_value,
             stats->mean_x100, stats->median_x2, stats->variance_x100,
             stats->peak, track->style);
}

void met_render_spark(const Track *track, const char *mode, int width,
                      char *output, size_t cap) {
    Stats stats;
    int column = 0;
    int64_t span = 0;
    const char *palette = ".:|#@";
    if (strcmp(mode, "wave") == 0) {
        palette = ".~-+*";
    } else if (strcmp(mode, "heat") == 0) {
        palette = "-=+*#";
    }
    met_compute(track, &stats);
    span = stats.max_value - stats.min_value;
    if ((size_t)width >= cap) {
        width = (int)(cap - 1);
    }
    for (column = 0; column < width; ++column) {
        int index = (column * track->bars) / width;
        int64_t value = track->values[index];
        int64_t level = span == 0 ? 2 : ((value - stats.min_value) * 4) / span;
        if (level < 0) {
            level = 0;
        }
        if (level > 4) {
            level = 4;
        }
        output[column] = palette[level];
    }
    output[width] = '\0';
}
