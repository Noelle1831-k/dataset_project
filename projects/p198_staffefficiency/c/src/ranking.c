#include "app.h"

int efficiency(const Employee *emp) {
    int score = 100;
    score += emp->skill * 3;
    score += emp->perf * 5;
    score += emp->completed * 8;
    score += emp->trainings * 2;
    score -= emp->wage / 100;
    return score;
}

static int compare_rank(const void *left, const void *right) {
    Employee *a = *(Employee **)left;
    Employee *b = *(Employee **)right;
    int score_a = efficiency(a);
    int score_b = efficiency(b);
    if (score_a != score_b) {
        if (score_a > score_b) {
            return -1;
        }
        return 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int ranked(State *st, int limit, Employee **out, int *scores) {
    int total = st->emp_count;
    int count = 0;
    int i = 0;
    for (i = 0; i < total; i++) {
        out[i] = &st->employees[i];
    }
    if (total > 1) {
        qsort(out, (size_t)total, sizeof(Employee *), compare_rank);
    }
    count = total;
    if (limit < count) {
        count = limit;
    }
    for (i = 0; i < count; i++) {
        scores[i] = efficiency(out[i]);
    }
    return count;
}
