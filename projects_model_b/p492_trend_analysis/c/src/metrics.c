#include "common.h"

static int compare_scores(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

Summary met_summarize(const Registry *registry) {
    Summary result;
    memset(&result, 0, sizeof(result));
    memcpy(result.top, "-", 2);
    if (registry->count == 0) {
        return result;
    }
    int64_t scores[MAX_ITEMS];
    const int count = registry->count;
    for (int index = 0; index < count; ++index) {
        scores[index] = dom_score(&registry->items[index]);
    }
    qsort(scores, (size_t)count, sizeof(int64_t), compare_scores);
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += scores[index];
    }
    result.count = count;
    result.mean = total / count;
    if (count % 2 == 1) {
        result.median = scores[count / 2];
    } else {
        result.median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
    }
    const int rank = (9 * count + 9) / 10;
    result.p90 = scores[rank - 1];
    const int64_t limit = (result.mean * 3) / 2;
    for (int index = 0; index < count; ++index) {
        if (scores[index] > limit) {
            ++result.outliers;
        }
    }
    const Entity *best = &registry->items[0];
    for (int index = 1; index < count; ++index) {
        const Entity *candidate = &registry->items[index];
        const int64_t a = dom_score(candidate);
        const int64_t b = dom_score(best);
        if (a > b || (a == b && strcmp(candidate->id, best->id) < 0)) {
            best = candidate;
        }
    }
    memcpy(result.top, best->id, strlen(best->id) + 1);
    return result;
}

void met_report(const Registry *registry) {
    const Summary result = met_summarize(registry);
    printf("REPORT count=%" PRId64 " mean=%" PRId64 " median=%" PRId64
           " p90=%" PRId64 " outliers=%" PRId64 " top=%s\n",
           result.count, result.mean, result.median, result.p90,
           result.outliers, result.top);
}
