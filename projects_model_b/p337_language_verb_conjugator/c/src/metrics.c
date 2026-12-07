#include "common.h"

static int score_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    return a > b ? 1 : 0;
}

void met_report(Registry *reg, Journal *journal, Output *out) {
    (void)journal;
    int64_t *scores = (int64_t *)malloc((size_t)reg->count * sizeof(int64_t));
    if (scores == NULL && reg->count > 0) return out_error(out, ST_BAD_ARG);
    for (int i = 0; i < reg->count; ++i) scores[i] = reg->items[i].score;
    qsort(scores, (size_t)reg->count, sizeof(int64_t), score_compare);
    int count = reg->count;
    int64_t total = 0;
    for (int i = 0; i < count; ++i) total += scores[i];
    int64_t mean = count ? total / count : 0;
    int64_t median = count ? scores[(count - 1) / 2] : 0;
    int64_t p90 = count ? scores[((count - 1) * 90) / 100] : 0;
    int irregular = 0;
    int drills = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].irregular == 1) irregular++;
        drills += reg->items[i].drills;
    }
    snprintf(out->lines[0], OUT_LINE_LEN,
             "OK REPORT count=%d avg=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " irregular=%d drills=%d",
             count, mean, median, p90, irregular, drills);
    out->count = 1;
    free(scores);
}
