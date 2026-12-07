#include "common.h"

static int score_order(const void *left, const void *right) {
    Colony *a = *(Colony *const *)left;
    Colony *b = *(Colony *const *)right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_rank(Registry *reg, Colony **out) {
    int count = reg_count(reg);
    for (int i = 0; i < count; i++) {
        out[i] = reg_at(reg, i);
    }
    qsort(out, (size_t)count, sizeof(Colony *), score_order);
    return count;
}

int srch_top(Registry *reg, Colony **out, int limit) {
    if (limit <= 0) {
        return 0;
    }
    Colony *ranked[REG_CAP];
    int count = srch_rank(reg, ranked);
    int selected = count < limit ? count : limit;
    for (int i = 0; i < selected; i++) {
        out[i] = ranked[i];
    }
    return selected;
}

int srch_by_score(Registry *reg, Colony **out, int64_t minimum) {
    int count = 0;
    for (int i = 0; i < reg_count(reg); i++) {
        Colony *colony = reg_at(reg, i);
        if (dom_score(colony) >= minimum) {
            out[count++] = colony;
        }
    }
    return count;
}
