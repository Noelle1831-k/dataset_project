#include "common.h"

#include <stdlib.h>

static const char *REPORT_KEYS[] = {"style"};

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static void sort_values(int64_t *values, int count) {
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
}

static int64_t metric_mean(const int64_t *values, int count) {
    if (count == 0) return 0;
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

static int64_t metric_median(int64_t *values, int count) {
    if (count == 0) return 0;
    sort_values(values, count);
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int64_t metric_p90(int64_t *values, int count) {
    if (count == 0) return 0;
    sort_values(values, count);
    int index = count * 9 / 10;
    if (index > count - 1) index = count - 1;
    return values[index];
}

const char *met_report(const Registry *registry, const Pairs *pairs, OutLines *out) {
    const char *error = lex_require(pairs, REPORT_KEYS, 1, NULL, 0);
    if (error != NULL) {
        return error;
    }
    const char *style_name = lex_value(pairs, "style");
    bool filtered = style_name != NULL;
    int style = 0;
    if (filtered) {
        style = dom_style_from_name(style_name);
        if (style < 0) return "ARG";
    }
    const Ninja *all[MAX_NINJAS];
    int total = reg_all(registry, all, MAX_NINJAS);
    int64_t hps[MAX_NINJAS];
    int count = 0;
    int64_t total_wins = 0;
    for (int i = 0; i < total; ++i) {
        if (!filtered || all[i]->style == (StyleId)style) {
            hps[count++] = all[i]->hp;
            total_wins += all[i]->wins;
        }
    }
    int64_t maximum = 0;
    int64_t minimum = 0;
    if (count > 0) {
        maximum = hps[0];
        minimum = hps[0];
        for (int i = 1; i < count; ++i) {
            if (hps[i] > maximum) maximum = hps[i];
            if (hps[i] < minimum) minimum = hps[i];
        }
    }
    int64_t median_values[MAX_NINJAS];
    for (int i = 0; i < count; ++i) median_values[i] = hps[i];
    int64_t p90_values[MAX_NINJAS];
    for (int i = 0; i < count; ++i) p90_values[i] = hps[i];
    char *slot = out_next(out);
    if (slot == NULL) return NULL;
    snprintf(slot, OUT_LEN, "REPORT count=%d mean_hp=%" PRId64 " median_hp=%" PRId64
             " p90_hp=%" PRId64 " max_hp=%" PRId64 " min_hp=%" PRId64
             " total_wins=%" PRId64,
             count, metric_mean(hps, count), metric_median(median_values, count),
             metric_p90(p90_values, count), maximum, minimum, total_wins);
    out->count += 1;
    return NULL;
}
