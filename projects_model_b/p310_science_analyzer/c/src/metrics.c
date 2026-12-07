#include "common.h"

int64_t met_trunc_div(int64_t total, int64_t count) {
    int64_t magnitude = total < 0 ? -total : total;
    int64_t quotient = magnitude / count;
    return total < 0 ? -quotient : quotient;
}

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

StatusCode met_compute_stats(const SampleList *items, Stats *stats) {
    int64_t *values = NULL;
    size_t index = 0;
    memset(stats, 0, sizeof(*stats));
    if (items->count == 0) return ST_EMPTY;
    values = (int64_t *)malloc(items->count * sizeof(int64_t));
    if (values == NULL) return ST_INTERNAL;
    for (index = 0; index < items->count; index += 1) values[index] = items->items[index].value;
    qsort(values, items->count, sizeof(int64_t), compare_values);
    stats->n = items->count;
    for (index = 0; index < items->count; index += 1) stats->sum += values[index];
    stats->minimum = values[0];
    stats->maximum = values[items->count - 1];
    stats->mean = met_trunc_div(stats->sum, (int64_t)stats->n);
    stats->p25 = values[((stats->n - 1) * 25) / 100];
    stats->median = values[((stats->n - 1) * 50) / 100];
    stats->p75 = values[((stats->n - 1) * 75) / 100];
    stats->iqr = stats->p75 - stats->p25;
    for (index = 0; index < items->count; index += 1) {
        if (2 * values[index] < 2 * stats->p25 - 3 * stats->iqr ||
            2 * values[index] > 2 * stats->p75 + 3 * stats->iqr) {
            stats->outliers += 1;
        }
    }
    free(values);
    return ST_OK;
}

void met_print_report(const SampleList *items, const char *group, FILE *out) {
    Stats stats;
    if (met_compute_stats(items, &stats) != ST_OK) {
        fprintf(out, "ERR EMPTY\n");
        return;
    }
    fprintf(out,
            "OK REPORT group=%s n=%zu sum=%" PRId64 " min=%" PRId64 " max=%" PRId64
            " mean=%" PRId64 " median=%" PRId64 " p25=%" PRId64 " p75=%" PRId64
            " iqr=%" PRId64 " outliers=%zu\n",
            group, stats.n, stats.sum, stats.minimum, stats.maximum, stats.mean,
            stats.median, stats.p25, stats.p75, stats.iqr, stats.outliers);
}

void met_print_filter(const SampleList *items, FILE *out) {
    size_t index = 0;
    fprintf(out, "OK FILTER count=%zu\n", items->count);
    for (index = 0; index < items->count; index += 1) {
        const Sample *item = &items->items[index];
        fprintf(out, "ROW id=%s group=%s value=%" PRId64 " weight=%" PRId64 " score=%" PRId64 "\n",
                item->id, item->group, item->value, item->weight, dom_score(item));
    }
}

void met_print_leaderboard(const SampleList *items, FILE *out) {
    size_t index = 0;
    fprintf(out, "OK LEADERBOARD count=%zu\n", items->count);
    for (index = 0; index < items->count; index += 1) {
        const Sample *item = &items->items[index];
        fprintf(out, "RANK pos=%zu id=%s score=%" PRId64 " value=%" PRId64 " weight=%" PRId64 "\n",
                index + 1, item->id, dom_score(item), item->value, item->weight);
    }
}
