#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b;
}

int64_t met_median(int64_t *vals, int count) {
    if (count == 0) return 0;
    qsort(vals, (size_t)count, sizeof(int64_t), cmp_i64);
    if (count % 2 == 1) return vals[count / 2];
    return (vals[count / 2 - 1] + vals[count / 2]) / 2;
}

int64_t met_percentile90(int64_t *vals, int count) {
    if (count == 0) return 0;
    qsort(vals, (size_t)count, sizeof(int64_t), cmp_i64);
    int64_t rank = (90 * (int64_t)count + 99) / 100;
    return vals[rank - 1];
}

void met_summary(const Registry *registry, int64_t revision, Summary *summary) {
    int64_t values[MAX_ISSUES];
    int count = 0;
    memset(summary, 0, sizeof(*summary));
    for (int i = 0; i < registry->nissues; i++) {
        values[count++] = dom_weight(registry->issues[i].severity);
    }
    summary->files = registry->nfiles;
    summary->issues = count;
    summary->rev = revision;
    for (int i = 0; i < count; i++) {
        summary->risk += values[i];
        if (values[i] == 90) summary->critical++;
    }
    summary->median = met_median(values, count);
    summary->p90 = met_percentile90(values, count);
}

void met_render(const Summary *summary) {
    printf("REPORT files=%" PRId64 " issues=%" PRId64 " risk=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " critical=%" PRId64 " rev=%" PRId64 "\n",
           summary->files, summary->issues, summary->risk, summary->median, summary->p90, summary->critical, summary->rev);
}

void met_inspect(const IssueRec *record) {
    printf("ISSUE %s file=%s rule=%s severity=%s line=%" PRId64 " weight=%d\n",
           record->id, record->file_id, record->rule, record->severity, record->line, dom_weight(record->severity));
}
