#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int cmp_rank(const void *left, const void *right) {
    const Expression *a = (const Expression *)left;
    const Expression *b = (const Expression *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->id, b->id);
}

static int64_t median_of(const int64_t *scores, int count) {
    int middle;
    if (count == 0) return 0;
    middle = count / 2;
    if (count % 2 == 1) return scores[middle];
    return (scores[middle - 1] + scores[middle]) / 2;
}

static int64_t percentile_of(const int64_t *scores, int count, int percent) {
    int index;
    if (count == 0) return 0;
    index = (percent * count + 99) / 100 - 1;
    return scores[index];
}

void met_report(const Registry *reg, const Args *args) {
    Expression ordered[MAX_REG];
    int64_t scores[MAX_REG];
    int total, i, regions = 0, active = 0, high = 0;
    int64_t sum = 0, mean;
    if (args->count != 0) { printf("ERR ARG\n"); return; }
    total = reg_ordered(reg, ordered);
    for (i = 0; i < total; ++i) {
        scores[i] = ordered[i].score;
        sum += ordered[i].score;
        if (ordered[i].score >= 9000) ++high;
        if (!ordered[i].archived) ++active;
        if (i == 0) {
            ++regions;
        } else {
            int j, seen = 0;
            for (j = 0; j < i; ++j) {
                if (strcmp(ordered[j].region, ordered[i].region) == 0) { seen = 1; break; }
            }
            if (!seen) ++regions;
        }
    }
    qsort(scores, (size_t)total, sizeof(int64_t), cmp_i64);
    mean = total == 0 ? 0 : sum / total;
    if (total > 1) qsort(ordered, (size_t)total, sizeof(Expression), cmp_rank);
    printf("REPORT ENTRIES=%d ACTIVE=%d REGIONS=%d HIGH=%d MEAN=%" PRId64
           " MEDIAN=%" PRId64 " P90=%" PRId64 " TOP=%s\n",
           total, active, regions, high, mean, median_of(scores, total),
           percentile_of(scores, total, 90), total == 0 ? "-" : ordered[0].id);
}
