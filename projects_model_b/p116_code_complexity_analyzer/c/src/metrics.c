#include "common.h"

static int met_score_order(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_rank(char *out, size_t cap, int position, const Record *record) {
    snprintf(out, cap, "OK RANK rank=%d id=%s score=%" PRId64 " risk=%s",
             position, record->ident, dom_score(record), dom_risk(record));
}

void met_inspection(char *out, size_t cap, const Record *record) {
    char advice[128];
    dom_suggestions(record, advice, sizeof(advice));
    snprintf(out, cap,
             "OK INSPECT id=%s score=%" PRId64 " risk=%s cyclomatic=%" PRId64
             " nesting=%" PRId64 " duplication=%" PRId64 " loc=%" PRId64
             " revisions=%d suggestions=%s",
             record->ident, dom_score(record), dom_risk(record),
             record->cyclomatic, record->nesting, record->duplication,
             record->loc, record->revisions, advice);
}

void met_report(char *out, size_t cap, const Record *records, size_t count) {
    int64_t *scores = (int64_t *)malloc(count * sizeof(int64_t));
    if (scores == NULL) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int low = 0, medium = 0, high = 0, critical = 0;
    for (size_t index = 0; index < count; ++index) {
        scores[index] = dom_score(&records[index]);
        const char *risk = dom_risk(&records[index]);
        if (strcmp(risk, "LOW") == 0) low += 1;
        else if (strcmp(risk, "MEDIUM") == 0) medium += 1;
        else if (strcmp(risk, "HIGH") == 0) high += 1;
        else critical += 1;
    }
    qsort(scores, count, sizeof(int64_t), met_score_order);
    int64_t total = 0;
    for (size_t index = 0; index < count; ++index) total += scores[index];
    int64_t mean = total / (int64_t)count;
    int64_t median = scores[(count - 1) / 2];
    size_t rank = (9 * count + 9) / 10;
    int64_t p90 = scores[rank - 1];
    snprintf(out, cap,
             "OK REPORT count=%zu mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " min=%" PRId64 " max=%" PRId64
             " low=%d medium=%d high=%d critical=%d",
             count, mean, median, p90, scores[0], scores[count - 1],
             low, medium, high, critical);
    free(scores);
}
