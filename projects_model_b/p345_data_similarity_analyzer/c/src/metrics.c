#include "common.h"
i64 met_jaccard(const Dataset *left, const Dataset *right) {
    i64 inter = dom_intersection(left, right);
    i64 union_size = (i64)left->count + (i64)right->count - inter;
    if (union_size == 0) {
        return SCALE;
    }
    return (inter * SCALE) / union_size;
}
static i64 integer_sqrt(i64 value) {
    i64 low = 0;
    i64 high = SCALE;
    while (low <= high) {
        i64 mid = (low + high) / 2;
        if (mid * mid <= value) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return low - 1;
}
i64 met_cosine(const Dataset *left, const Dataset *right) {
    i64 inter = dom_intersection(left, right);
    if (inter == 0 || left->count == 0 || right->count == 0) {
        return 0;
    }
    i64 numerator = (i64)SCALE * SCALE * inter * inter;
    i64 denominator = (i64)left->count * (i64)right->count;
    return integer_sqrt(numerator / denominator);
}
i64 met_similarity(const Dataset *left, const Dataset *right, const char *metric) {
    if (strcmp(metric, "cosine") == 0) {
        return met_cosine(left, right);
    }
    return met_jaccard(left, right);
}
static int score_cmp(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    return (a > b) - (a < b);
}
Summary met_summarize(const i64 *scores, int count) {
    Summary summary = {0, 0, 0, 0, 0};
    i64 ordered[REG_MAX_ITEMS];
    if (count <= 0) {
        return summary;
    }
    if (count > REG_MAX_ITEMS) {
        count = REG_MAX_ITEMS;
    }
    for (int index = 0; index < count; index++) {
        ordered[index] = scores[index];
    }
    qsort(ordered, (size_t)count, sizeof(i64), score_cmp);
    i64 total = 0;
    for (int index = 0; index < count; index++) {
        total += ordered[index];
    }
    summary.count = count;
    summary.mean = total / count;
    if (count % 2 == 1) {
        summary.median = ordered[count / 2];
    } else {
        summary.median = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    int rank = (90 * count + 99) / 100;
    summary.p90 = ordered[rank - 1];
    for (int index = 0; index < count; index++) {
        if (ordered[index] + 2000 < summary.mean) {
            summary.outliers++;
        }
    }
    return summary;
}
