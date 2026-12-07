#include "app.h"

int score_of(const Task *task) {
    int capped = task->dur;
    if (capped > 600) {
        capped = 600;
    }
    return task->prio * 1000 + (100 - task->progress) * 3 + (600 - capped);
}

static int compare_rank(const void *left, const void *right) {
    const Task *one = (const Task *)left;
    const Task *two = (const Task *)right;
    int score_one = score_of(one);
    int score_two = score_of(two);
    if (score_one != score_two) {
        return score_two - score_one;
    }
    return strcmp(one->id, two->id);
}

int rank_tasks(const Store *store, int limit, Task *out, int cap) {
    Task candidates[MAX_TASKS];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        if (strcmp(status_of(&store->tasks[index]), "open") == 0) {
            candidates[count] = store->tasks[index];
            count += 1;
        }
        index += 1;
    }
    qsort(candidates, (size_t)count, sizeof(Task), compare_rank);
    int picked = 0;
    while (picked < count && picked < limit && picked < cap) {
        out[picked] = candidates[picked];
        picked += 1;
    }
    return picked;
}

static int compare_plan(const void *left, const void *right) {
    const Task *one = (const Task *)left;
    const Task *two = (const Task *)right;
    if (one->start != two->start) {
        return one->start < two->start ? -1 : 1;
    }
    if (one->dur != two->dur) {
        return one->dur < two->dur ? -1 : 1;
    }
    return strcmp(one->id, two->id);
}

int plan_slots(const Store *store, PlanEntry *out, int cap) {
    Task candidates[MAX_TASKS];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        if (strcmp(status_of(&store->tasks[index]), "open") == 0) {
            candidates[count] = store->tasks[index];
            count += 1;
        }
        index += 1;
    }
    qsort(candidates, (size_t)count, sizeof(Task), compare_plan);
    int cursor = 0;
    int planned = 0;
    while (planned < count && planned < cap) {
        int effective = candidates[planned].start;
        if (effective < cursor) {
            effective = cursor;
        }
        cursor = effective + candidates[planned].dur;
        snprintf(out[planned].id, sizeof(out[planned].id), "%s", candidates[planned].id);
        out[planned].eff_start = effective;
        out[planned].eff_end = cursor;
        out[planned].slack = effective - candidates[planned].start;
        planned += 1;
    }
    return planned;
}
