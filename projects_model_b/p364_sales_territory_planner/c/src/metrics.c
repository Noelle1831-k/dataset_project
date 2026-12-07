#include "common.h"

static int compare_scores(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

StatusCode met_build(const Registry *registry, int64_t history, Report *out) {
    memset(out, 0, sizeof(*out));
    out->count = registry->count;
    out->history = history;
    int64_t *scores = NULL;
    if (registry->count > 0) {
        scores = malloc(sizeof(int64_t) * (size_t)registry->count);
        if (scores == NULL) return ST_BAD_ARG;
    }
    int64_t total_score = 0;
    for (int index = 0; index < registry->count; index++) {
        const Territory *entity = &registry->items[index];
        out->quota += entity->quota;
        out->revenue += entity->revenue;
        out->customers += entity->customers;
        int64_t score = dom_score(entity);
        scores[index] = score;
        total_score += score;
        if (score < 4000) out->low++;
    }
    if (out->quota > 0) {
        out->attainment = (out->revenue * 10000LL) / out->quota;
        if (out->attainment > 10000LL) out->attainment = 10000LL;
    }
    qsort(scores, (size_t)registry->count, sizeof(int64_t), compare_scores);
    if (out->count > 0) {
        out->mean = total_score / out->count;
        if (out->count % 2 == 1) {
            out->median = scores[out->count / 2];
        } else {
            out->median = (scores[out->count / 2 - 1] + scores[out->count / 2]) / 2;
        }
        out->p90 = scores[((out->count - 1) * 90) / 100];
    }
    free(scores);
    return ST_OK;
}

void met_format(const Report *report, char *out, size_t cap) {
    snprintf(out, cap,
             "OK REPORT N=%" PRId64 " QUOTA=%" PRId64 " REVENUE=%" PRId64
             " CUSTOMERS=%" PRId64 " ATTAINMENT_BPS=%" PRId64
             " MEAN_SCORE=%" PRId64 " MEDIAN_SCORE=%" PRId64
             " P90_SCORE=%" PRId64 " LOW_COVERAGE=%" PRId64
             " HISTORY=%" PRId64,
             report->count, report->quota, report->revenue, report->customers,
             report->attainment, report->mean, report->median, report->p90,
             report->low, report->history);
}
