#include "common.h"

static int met_compare_score(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    return a > b ? 1 : 0;
}

MetReport met_calculate(const DomEntry *rows, size_t count) {
    MetReport report;
    memset(&report, 0, sizeof(report));
    report.count = (int64_t)count;
    if (count == 0) return report;
    int64_t *scores = malloc(count * sizeof(int64_t));
    if (scores == NULL) {
        report.count = 0;
        return report;
    }
    int64_t total = 0;
    for (size_t index = 0; index < count; index++) {
        scores[index] = rows[index].risk;
        total += rows[index].risk;
        if (rows[index].risk >= 700) report.blocked++;
    }
    qsort(scores, count, sizeof(int64_t), met_compare_score);
    report.mean = total / report.count;
    report.median = scores[(count - 1) / 2];
    report.min = scores[0];
    report.max = scores[count - 1];
    report.p90 = scores[((count - 1) * 90) / 100];
    free(scores);
    return report;
}

void met_print_report(const DomEntry *rows, size_t count) {
    MetReport report = met_calculate(rows, count);
    printf("REPORT active=%lld blocked=%lld mean=%lld median=%lld min=%lld max=%lld p90=%lld\n",
           (long long)report.count, (long long)report.blocked, (long long)report.mean,
           (long long)report.median, (long long)report.min, (long long)report.max,
           (long long)report.p90);
}
