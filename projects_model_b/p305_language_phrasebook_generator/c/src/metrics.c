#include "common.h"

int64_t met_mastery(int correct, int attempts) {
    if (attempts <= 0) return 0;
    return (int64_t)correct * 10000 / attempts;
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

void met_summarize(const int64_t *scores, int count, Summary *summary) {
    memset(summary, 0, sizeof(*summary));
    if (count <= 0) return;
    int64_t ordered[MAX_BOOKS];
    for (int i = 0; i < count; i++) ordered[i] = scores[i];
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t total = 0;
    for (int i = 0; i < count; i++) total += ordered[i];
    int middle = count / 2;
    summary->count = count;
    summary->mean = total / count;
    summary->median = count % 2 == 1 ? ordered[middle] :
                      (ordered[middle - 1] + ordered[middle]) / 2;
    summary->maximum = ordered[count - 1];
    summary->minimum = ordered[0];
}

void met_summary_line(const int64_t *scores, int count, char *line, size_t size) {
    Summary summary;
    met_summarize(scores, count, &summary);
    snprintf(line, size,
             "SUMMARY count=%d mean=%" PRId64 " median=%" PRId64
             " max=%" PRId64 " min=%" PRId64,
             summary.count, summary.mean, summary.median,
             summary.maximum, summary.minimum);
}
