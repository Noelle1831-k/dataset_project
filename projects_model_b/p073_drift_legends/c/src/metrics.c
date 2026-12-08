#include "common.h"

static int score_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

static Summary summarize(const Run *runs, int count) {
    Summary summary = {0, 0, 0, 0, 0, 0, 0};
    int64_t *scores = NULL;
    if (count > 0) {
        scores = malloc(sizeof(int64_t) * (size_t)count);
    }
    if (count > 0 && scores == NULL) {
        return summary;
    }
    for (int index = 0; index < count; index++) {
        scores[index] = runs[index].score;
        summary.total += runs[index].score;
        if (strcmp(runs[index].grade, "LEGEND") == 0) {
            summary.legends++;
        }
    }
    summary.count = count;
    if (count > 0) {
        qsort(scores, (size_t)count, sizeof(int64_t), score_compare);
        int middle = count / 2;
        if (count % 2 == 0) {
            summary.median = (scores[middle - 1] + scores[middle]) / 2;
        } else {
            summary.median = scores[middle];
        }
        summary.mean = summary.total / summary.count;
        summary.best = scores[count - 1];
        summary.spread = scores[count - 1] - scores[0];
    }
    free(scores);
    return summary;
}

void met_report(const Run *runs, int count) {
    Summary summary = summarize(runs, count);
    printf("OK REPORT count=%" PRId64 " total=%" PRId64 " mean=%" PRId64
           " median=%" PRId64 " best=%" PRId64 " spread=%" PRId64
           " legends=%" PRId64 "\n",
           summary.count, summary.total, summary.mean, summary.median,
           summary.best, summary.spread, summary.legends);
}

void met_filter(const Run *runs, int count) {
    printf("OK FILTER count=%d\n", count);
    for (int index = 0; index < count; index++) {
        printf("ROW driver=%s car=%s score=%" PRId64 " class=%s\n",
               runs[index].driver, runs[index].car, runs[index].score, runs[index].grade);
    }
}

void met_board(const Run *runs, int count) {
    printf("OK LEADERBOARD count=%d\n", count);
    for (int index = 0; index < count; index++) {
        printf("RANK pos=%d driver=%s score=%" PRId64 "\n",
               index + 1, runs[index].driver, runs[index].score);
    }
}
