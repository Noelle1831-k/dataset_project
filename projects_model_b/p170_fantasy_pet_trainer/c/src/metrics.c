#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static int64_t median_of(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int middle = (count - 1) / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle] + values[middle + 1]) / 2;
}

static int64_t percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) return 0;
    int index = ((count - 1) * percent) / 100;
    return values[index];
}

void met_report(const Registry *reg, char *out) {
    int count = reg->count;
    int64_t sum = reg_total_sum(reg);
    if (count == 0) {
        strcpy(out, "REPORT count=0 sum=0 mean=0 median=0 p90=0 outliers=0 leader=-");
        return;
    }
    int64_t mean = sum / count;
    int64_t values[REGISTRY_CAP];
    Pet order[REGISTRY_CAP];
    int outliers = 0;
    for (int index = 0; index < count; index++) {
        values[index] = dom_total(&reg->pets[index]);
        order[index] = reg->pets[index];
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    qsort(order, (size_t)count, sizeof(Pet), srch_rank_compare);
    for (int index = 0; index < count; index++) {
        if (values[index] > mean * 2) outliers++;
    }
    snprintf(out, OUTPUT_CAP,
             "REPORT count=%d sum=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " outliers=%d leader=%s",
             count, sum, mean, median_of(values, count),
             percentile(values, count, 90), outliers, order[0].id);
}
