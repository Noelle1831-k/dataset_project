#include "common.h"

int64_t met_mean(int64_t total, int64_t count) {
    return count == 0 ? 0 : total / count;
}

static int met_compare_int(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_median(const Unit *units, int n) {
    if (n <= 0) {
        return 0;
    }
    int64_t values[MAX_UNITS];
    for (int i = 0; i < n; ++i) {
        values[i] = units[i].hp;
    }
    qsort(values, (size_t)n, sizeof(int64_t), met_compare_int);
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

void met_report(Unit *units, int n, int64_t top) {
    int active = 0;
    int64_t hp_total = 0;
    int64_t atk_total = 0;
    for (int i = 0; i < n; ++i) {
        if (units[i].status == 0) {
            active += 1;
        }
        hp_total += units[i].hp;
        atk_total += units[i].atk;
    }
    printf("SUMMARY count=%d active=%d kia=%d hp_total=%" PRId64
           " atk_mean=%" PRId64 " hp_median=%" PRId64 "\n",
           n, active, n - active, hp_total, met_mean(atk_total, n),
           met_median(units, n));
    int leaders = srch_top(units, n, top);
    for (int i = 0; i < leaders; ++i) {
        printf("RANK rank=%d id=%s score=%" PRId64 " hp=%" PRId64
               " atk=%" PRId64 " role=%s\n", i + 1, units[i].eid,
               dom_score(&units[i]), units[i].hp, units[i].atk, units[i].role);
    }
}
