#include "common.h"

void met_out_init(Output *out) {
    out->count = 0;
}

void met_out_add(Output *out, const char *line) {
    if (out->count >= OUT_MAX) {
        return;
    }
    snprintf(out->lines[out->count], OUT_WIDTH, "%s", line);
    out->count += 1;
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Stats met_calculate(const int64_t *values, int count) {
    Stats stats = {0, 0, 0, 0, 0, 0};
    if (count <= 0) {
        return stats;
    }
    int64_t *ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return stats;
    }
    for (int i = 0; i < count; i++) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        total += ordered[i];
    }
    stats.mean = total / count;
    stats.median = ordered[(count - 1) / 2];
    int p90_rank = (90 * count + 99) / 100;
    stats.p90 = ordered[p90_rank - 1];
    stats.maximum = ordered[count - 1];
    stats.minimum = ordered[0];
    int64_t outliers = 0;
    for (int i = 0; i < count; i++) {
        int64_t deviation = ordered[i] - stats.mean;
        if (deviation < 0) {
            deviation = -deviation;
        }
        if (deviation > 200) {
            outliers += 1;
        }
    }
    stats.outliers = outliers;
    free(ordered);
    return stats;
}

StatusCode met_report(const Registry *registry, Output *out) {
    int64_t scores[MAX_SKILLS];
    for (int i = 0; i < registry->count; i++) {
        scores[i] = dom_score_skill(&registry->items[i]);
    }
    Bands bands = reg_bands(registry);
    Stats stats = met_calculate(scores, registry->count);
    char line[OUT_WIDTH];
    snprintf(line, sizeof(line),
             "SUMMARY skills=%d ready=%d training=%d blocked=%d",
             registry->count, bands.ready, bands.training, bands.blocked);
    met_out_add(out, line);
    snprintf(line, sizeof(line),
             "STATS mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " max=%" PRId64 " min=%" PRId64 " outliers=%" PRId64,
             stats.mean, stats.median, stats.p90, stats.maximum,
             stats.minimum, stats.outliers);
    met_out_add(out, line);
    return ST_OK;
}
