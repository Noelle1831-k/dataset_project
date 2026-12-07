#include "common.h"

static int compare_ranked(const void *left, const void *right) {
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    if (a->run->steps != b->run->steps) {
        return a->run->steps < b->run->steps ? -1 : 1;
    }
    return (a->run->run_id > b->run->run_id) - (a->run->run_id < b->run->run_id);
}

int srch_rank(const Run *const *runs, int count, int limit, Ranked *out) {
    Ranked scored[MAX_RUNS];
    int total = 0;
    int index;
    if (limit <= 0 || count <= 0) {
        return 0;
    }
    for (index = 0; index < count && index < MAX_RUNS; ++index) {
        scored[index].value = met_score_run(runs[index]);
        scored[index].run = runs[index];
        total += 1;
    }
    qsort(scored, (size_t)total, sizeof(Ranked), compare_ranked);
    if (total > limit) {
        total = limit;
    }
    for (index = 0; index < total; ++index) {
        out[index] = scored[index];
    }
    return total;
}

int srch_by_status(const Run *const *runs, int count, const char *status, Ranked *out) {
    int total = 0;
    int index;
    for (index = 0; index < count; ++index) {
        if (strcmp(runs[index]->status, status) == 0 && total < MAX_RUNS) {
            out[total].value = met_score_run(runs[index]);
            out[total].run = runs[index];
            total += 1;
        }
    }
    return total;
}

int srch_scan_range(const Run *const *runs, int count, int low, int high, Ranked *out) {
    int total = 0;
    int index;
    if (low > high) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        if (runs[index]->steps >= low && runs[index]->steps <= high && total < MAX_RUNS) {
            out[total].value = met_score_run(runs[index]);
            out[total].run = runs[index];
            total += 1;
        }
    }
    return total;
}
