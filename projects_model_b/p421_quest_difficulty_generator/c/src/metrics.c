#include "common.h"

static const char *const REPORT_KEYS[] = {"id"};

static int met_score_compare(const void *left, const void *right) {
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

static MetStats met_summarize(int64_t *scores, size_t count) {
    MetStats stats;
    memset(&stats, 0, sizeof(stats));
    if (count == 0) {
        return stats;
    }
    qsort(scores, count, sizeof(int64_t), met_score_compare);
    stats.count = (int64_t)count;
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) {
        total += scores[index];
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        stats.median = scores[middle];
    } else {
        stats.median = (scores[middle - 1] + scores[middle]) / 2;
    }
    int64_t rank = (90 * stats.count + 99) / 100;
    stats.p90 = scores[(size_t)(rank - 1)];
    stats.mean = total / stats.count;
    stats.min = scores[0];
    stats.max = scores[count - 1];
    return stats;
}

void met_report(const Registry *registry, const ParsedLine *line, StatusCode *status) {
    *status = lex_require_keys(line, REPORT_KEYS, 1);
    if (*status != ST_OK) {
        return;
    }
    const char *raw_id = lex_field_find(line, "id");
    if (raw_id != NULL) {
        char qid[LEX_MAX_ID + 1];
        *status = lex_parse_id(raw_id, qid);
        if (*status != ST_OK) {
            return;
        }
        int index = reg_find(registry, qid);
        if (index < 0) {
            *status = ST_NOT_FOUND;
            return;
        }
        const Quest *quest = &registry->items[index];
        printf("OK REPORT id=%s score=%" PRId64 " grade=%s power=%" PRId64
               " skill=%" PRId64 " time=%" PRId64 " tier=%" PRId64 "\n",
               qid, quest->score, quest->grade, quest->power, quest->skill,
               quest->time, quest->tier);
        return;
    }
    size_t count = registry->count;
    int64_t *scores = NULL;
    if (count > 0) {
        scores = (int64_t *)malloc(count * sizeof(int64_t));
        if (scores == NULL) {
            *status = ST_BAD_ARG;
            return;
        }
    }
    for (size_t index = 0; index < count; ++index) {
        scores[index] = registry->items[index].score;
    }
    MetStats stats = met_summarize(scores, count);
    free(scores);
    printf("OK REPORT count=%" PRId64 " mean=%" PRId64 " median=%" PRId64
           " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64 "\n",
           stats.count, stats.mean, stats.median, stats.p90, stats.min, stats.max);
}
