#include "common.h"
static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}
void met_report(Registry *reg, const char *symptom) {
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(symptom, "ALL") == 0 || strcmp(reg->items[i].symptom, symptom) == 0) count += 1;
    }
    if (count == 0) { printf("ERR EMPTY\n"); return; }
    int64_t *values = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (values == NULL) { printf("ERR STATE\n"); return; }
    int index = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(symptom, "ALL") == 0 || strcmp(reg->items[i].symptom, symptom) == 0)
            values[index++] = reg->items[i].severity;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    int64_t total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    int64_t median = count % 2 == 1 ? values[count / 2] : (values[count / 2 - 1] + values[count / 2]) / 2;
    int64_t mean_bp = total * 10000 / count;
    printf("OK REPORT symptom=%s count=%d mean_bp=%" PRId64 " median=%" PRId64 " max=%" PRId64 " min=%" PRId64 " spread=%" PRId64 "\n",
           symptom, count, mean_bp, median, values[count - 1], values[0], values[count - 1] - values[0]);
    free(values);
}
