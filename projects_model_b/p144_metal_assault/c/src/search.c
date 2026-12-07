#include "common.h"

int srch_filter(const Unit *units, int n, const char *role, Unit *out, int max) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (role == NULL || strcmp(units[i].role, role) == 0) {
            if (count < max) {
                out[count] = units[i];
                count += 1;
            }
        }
    }
    return count;
}

int srch_compare(const void *left, const void *right) {
    const Unit *a = (const Unit *)left;
    const Unit *b = (const Unit *)right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->atk != b->atk) {
        return a->atk > b->atk ? -1 : 1;
    }
    return strcmp(a->eid, b->eid);
}

void srch_sort(Unit *units, int n) {
    qsort(units, (size_t)n, sizeof(Unit), srch_compare);
}

int srch_top(Unit *units, int n, int64_t limit) {
    if (limit <= 0) {
        return 0;
    }
    srch_sort(units, n);
    if ((int64_t)n > limit) {
        return (int)limit;
    }
    return n;
}
