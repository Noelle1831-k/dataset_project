#include "common.h"

static int compare_by_id(const void *left, const void *right) {
    const Plan *a = *(Plan *const *)left;
    const Plan *b = *(Plan *const *)right;
    return strcmp(a->pid, b->pid);
}

static int compare_by_progress(const void *left, const void *right) {
    const Plan *a = *(Plan *const *)left;
    const Plan *b = *(Plan *const *)right;
    if (a->progress != b->progress) {
        return a->progress > b->progress ? -1 : 1;
    }
    return strcmp(a->pid, b->pid);
}

static int compare_by_score(const void *left, const void *right) {
    const Plan *a = *(Plan *const *)left;
    const Plan *b = *(Plan *const *)right;
    int64_t left_score = dom_score_plan(a);
    int64_t right_score = dom_score_plan(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp(a->pid, b->pid);
}

size_t srch_filter(Plan *const *plans, size_t count, const char *sector,
                   int64_t minimum, Plan **out) {
    size_t index;
    size_t matched = 0;
    for (index = 0; index < count; index++) {
        Plan *plan = plans[index];
        if (sector != NULL && strcmp(plan->sector, sector) != 0) {
            continue;
        }
        if (dom_score_plan(plan) < minimum) {
            continue;
        }
        out[matched++] = plan;
    }
    return matched;
}

void srch_sort(Plan **plans, size_t count, const char *mode) {
    if (strcmp(mode, "id") == 0) {
        qsort(plans, count, sizeof(Plan *), compare_by_id);
    } else if (strcmp(mode, "progress") == 0) {
        qsort(plans, count, sizeof(Plan *), compare_by_progress);
    } else {
        qsort(plans, count, sizeof(Plan *), compare_by_score);
    }
}
