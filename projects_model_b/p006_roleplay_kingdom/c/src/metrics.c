#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return left < right ? -1 : left > right;
}

static int64_t mean_values(const int64_t *values, int count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    return total / count;
}

static int64_t median_values(int64_t *values, int count) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(values[0]), compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t percentile_values(int64_t *values, int count, int percent) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(values[0]), compare_i64);
    int index = (percent * count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    return values[index];
}

StatusCode met_rollup(const Registry *registry, Result *result) {
    int64_t powers[REG_CAP];
    int64_t sorted[REG_CAP];
    int64_t stability[REG_CAP];
    for (int i = 0; i < registry->count; ++i) {
        powers[i] = dom_power(&registry->items[i]);
        sorted[i] = powers[i];
        stability[i] = registry->items[i].stability;
    }
    result_ok(result);
    char line[256];
    if (registry->count == 0) {
        result_add(result, "METRICS count=0 power_min=0 power_mean=0 power_median=0 power_p90=0 stability_mean=0");
        return ST_OK;
    }
    int64_t minimum = powers[0];
    for (int i = 1; i < registry->count; ++i) if (powers[i] < minimum) minimum = powers[i];
    int64_t median = median_values(sorted, registry->count);
    int64_t p90 = percentile_values(sorted, registry->count, 90);
    snprintf(line, sizeof(line), "METRICS count=%d power_min=%" PRId64
             " power_mean=%" PRId64 " power_median=%" PRId64 " power_p90=%" PRId64
             " stability_mean=%" PRId64, registry->count, minimum,
             mean_values(powers, registry->count), median, p90,
             mean_values(stability, registry->count));
    result_add(result, line);
    return ST_OK;
}

StatusCode met_state(const Registry *registry, int64_t turns, Result *result) {
    int64_t gold = 0, food = 0, troops = 0, pop = 0;
    int allies, wars;
    for (int i = 0; i < registry->count; ++i) {
        gold += registry->items[i].gold;
        food += registry->items[i].food;
        troops += registry->items[i].troops;
        pop += registry->items[i].pop;
    }
    reg_pair_counts(registry, &allies, &wars);
    result_ok(result);
    char line[256];
    snprintf(line, sizeof(line), "STATE kingdoms=%d turns=%" PRId64 " gold=%" PRId64
             " food=%" PRId64 " troops=%" PRId64 " pop=%" PRId64
             " allies=%d wars=%d", registry->count, turns, gold, food, troops, pop,
             allies, wars);
    result_add(result, line);
    return ST_OK;
}
