#include "common.h"
static int int_compare(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    return (left > right) - (left < right);
}
static int64_t median_value(int *values, int count) {
    qsort(values, (size_t)count, sizeof(int), int_compare);
    if (count % 2 == 1) return values[count / 2];
    return ((int64_t)values[count / 2 - 1] + values[count / 2]) / 2;
}
static int p90_value(int *values, int count) {
    qsort(values, (size_t)count, sizeof(int), int_compare);
    int index = (9 * count + 9) / 10 - 1;
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    return values[index];
}
int met_report(Registry *registry, const Journal *journal, char *out) {
    if (registry->count == 0) return ST_EMPTY;
    int fares[MAX_ROUTES];
    int minutes[MAX_ROUTES];
    int64_t total = 0;
    const Route *best = &registry->items[0];
    for (int i = 0; i < registry->count; ++i) {
        fares[i] = registry->items[i].fare;
        minutes[i] = registry->items[i].minutes;
        total += fares[i];
        int64_t score = dom_score(&registry->items[i]);
        int64_t best_score = dom_score(best);
        if (score > best_score || (score == best_score && strcmp(registry->items[i].id, best->id) < 0)) {
            best = &registry->items[i];
        }
    }
    int count = registry->count;
    int64_t mean_fare = total / count;
    int64_t median_fare = median_value(fares, count);
    int p90_minutes = p90_value(minutes, count);
    snprintf(out, OUT_SIZE,
             "REPORT routes=%d mean_fare=%" PRId64 " median_fare=%" PRId64
             " p90_minutes=%d best=%s best_score=%" PRId64 " ops=%d",
             count, mean_fare, median_fare, p90_minutes, best->id, dom_score(best), jrn_depth(journal));
    return ST_OK;
}
