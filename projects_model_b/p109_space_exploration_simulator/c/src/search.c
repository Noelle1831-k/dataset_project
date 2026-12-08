#include "common.h"

static FieldId active_sort_field;

static int compare_metric(const void *left, const void *right) {
    const Planet *a = *(const Planet *const *)left;
    const Planet *b = *(const Planet *const *)right;
    int av = dom_field_value(a, active_sort_field);
    int bv = dom_field_value(b, active_sort_field);
    if (av != bv) {
        return bv > av ? 1 : -1;
    }
    return strcmp(a->id, b->id);
}

static bool compare_value(int left, CompareOp op, int right) {
    if (op == OP_LT) return left < right;
    if (op == OP_LE) return left <= right;
    if (op == OP_GT) return left > right;
    if (op == OP_GE) return left >= right;
    return left == right;
}

int srch_filter(const Registry *reg, FieldId field, CompareOp op, int value,
                const Planet **rows, int max_rows) {
    const Planet *ordered[MAX_PLANETS];
    int total = reg_sorted(reg, ordered, MAX_PLANETS);
    int found = 0;
    for (int index = 0; index < total && found < max_rows; index++) {
        if (compare_value(dom_field_value(ordered[index], field), op, value)) {
            rows[found] = ordered[index];
            found++;
        }
    }
    return found;
}

int srch_leaderboard(const Registry *reg, FieldId field, int limit,
                     const Planet **rows, int max_rows) {
    const Planet *ordered[MAX_PLANETS];
    int total = reg_sorted(reg, ordered, MAX_PLANETS);
    active_sort_field = field;
    qsort(ordered, (size_t)total, sizeof(const Planet *), compare_metric);
    int count = total < limit ? total : limit;
    if (count > max_rows) {
        count = max_rows;
    }
    for (int index = 0; index < count; index++) {
        rows[index] = ordered[index];
    }
    return count;
}

void srch_metric_span(const Registry *reg, FieldId field, int *low, int *high) {
    const Planet *ordered[MAX_PLANETS];
    int total = reg_sorted(reg, ordered, MAX_PLANETS);
    *low = 0;
    *high = 0;
    if (total == 0) {
        return;
    }
    *low = dom_field_value(ordered[0], field);
    *high = *low;
    for (int index = 1; index < total; index++) {
        int value = dom_field_value(ordered[index], field);
        if (value < *low) *low = value;
        if (value > *high) *high = value;
    }
}
