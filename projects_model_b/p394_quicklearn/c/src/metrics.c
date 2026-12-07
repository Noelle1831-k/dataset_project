#include "common.h"

static int compare_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    return a > b ? 1 : 0;
}

int64_t met_mean(const int64_t *values, size_t count) {
    int64_t total = 0;
    size_t index = 0;
    if (count == 0) return 0;
    for (index = 0; index < count; ++index) total += values[index];
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *sorted_values, size_t count) {
    if (count % 2 == 1) return sorted_values[count / 2];
    return (sorted_values[count / 2 - 1] + sorted_values[count / 2]) / 2;
}

int64_t met_percentile90(const int64_t *sorted_values, size_t count) {
    size_t index = (size_t)(((int64_t)90 * (int64_t)count + 99) / 100 - 1);
    return sorted_values[index];
}

StatusCode met_report(const Registry *registry, Outcome *out) {
    size_t count = reg_size(registry);
    size_t index = 0;
    int64_t *ratings = NULL;
    int64_t *scores = NULL;
    int64_t median = 0;
    int64_t p90 = 0;
    char line[QL_LINE];
    if (count > 0) {
        ratings = (int64_t *)malloc(count * sizeof(int64_t));
        scores = (int64_t *)malloc(count * sizeof(int64_t));
        if (ratings == NULL || scores == NULL) {
            free(ratings);
            free(scores);
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < count; ++index) {
        ratings[index] = registry->items[index].rating;
        scores[index] = dom_score(&registry->items[index]);
    }
    qsort(ratings, count, sizeof(int64_t), compare_i64);
    qsort(scores, count, sizeof(int64_t), compare_i64);
    if (count > 0) {
        median = met_median(ratings, count);
        p90 = met_percentile90(ratings, count);
    }
    snprintf(line, sizeof(line),
             "OK REPORT total=%zu categories=%zu mean_rating=%" PRId64
             " median_rating=%" PRId64 " p90_rating=%" PRId64
             " mean_score=%" PRId64,
             count, reg_category_count(registry), met_mean(ratings, count),
             median, p90, met_mean(scores, count));
    out_push(out, line);
    free(ratings);
    free(scores);
    return ST_OK;
}
