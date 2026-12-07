#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_POINTS];
    for (int index = 0; index < count; index++) ordered[index] = values[index];
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) return ordered[count / 2];
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

void met_compute(const Dataset *dataset, Stats *stats) {
    memset(stats, 0, sizeof(*stats));
    stats->n = dataset->n;
    int64_t total = 0;
    for (int index = 0; index < dataset->n; index++) total += dataset->values[index];
    stats->mean = total / stats->n;
    stats->median = met_median(dataset->values, dataset->n);
    int64_t deviations[MAX_POINTS];
    for (int index = 0; index < dataset->n; index++) {
        int64_t delta = dataset->values[index] - stats->median;
        deviations[index] = delta < 0 ? -delta : delta;
    }
    stats->mad = met_median(deviations, dataset->n);
    stats->threshold = dom_threshold(dataset->sensitivity);
    stats->max_score = 0;
    for (int index = 0; index < dataset->n; index++) {
        int64_t raw = deviations[index] * SCORE_CAP / (stats->mad + 1);
        int score = raw > SCORE_CAP ? SCORE_CAP : (int)raw;
        stats->scores[index] = score;
        if (score >= stats->threshold) stats->anomalies++;
        if (score > stats->max_score) stats->max_score = score;
    }
    stats->rate = stats->anomalies * SCORE_CAP / stats->n;
    const char *status = dom_classify(stats->max_score, dataset->sensitivity);
    memcpy(stats->status, status, strlen(status) + 1);
}

void met_print_report(FILE *out, const Dataset *dataset, const Stats *stats) {
    fprintf(out,
            "REPORT id=%s n=%d mean=%" PRId64 " median=%" PRId64 " mad=%" PRId64
            " threshold=%d anomalies=%d rate=%d max_score=%d status=%s\n",
            dataset->id, stats->n, stats->mean, stats->median, stats->mad,
            stats->threshold, stats->anomalies, stats->rate, stats->max_score,
            stats->status);
    for (int index = 0; index < dataset->n; index++) {
        fprintf(out, "POINT index=%d value=%" PRId64 " score=%d status=%s\n",
                index, dataset->values[index], stats->scores[index],
                dom_classify(stats->scores[index], dataset->sensitivity));
    }
}

void met_print_filter_row(FILE *out, const Dataset *dataset, const Stats *stats) {
    fprintf(out, "FILTER id=%s name=%s n=%d max_score=%d rate=%d anomalies=%d status=%s\n",
            dataset->id, dataset->name, stats->n, stats->max_score, stats->rate,
            stats->anomalies, stats->status);
}

int met_metric_value(const Stats *stats, const char *mode) {
    if (strcmp(mode, "rate") == 0) return stats->rate;
    if (strcmp(mode, "anomalies") == 0) return stats->anomalies;
    return stats->max_score;
}

void met_print_rank_row(FILE *out, int position, const Dataset *dataset,
                        const Stats *stats, const char *mode) {
    fprintf(out, "RANK position=%d id=%s name=%s by=%s value=%d\n",
            position, dataset->id, dataset->name, mode, met_metric_value(stats, mode));
}
