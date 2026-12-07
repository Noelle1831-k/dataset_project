#include "common.h"

static bool filter_key_allowed(const char *key) {
    const char *names[8] = {"status", "priority", "min_priority",
                            "max_priority", "from", "to", "sort", "limit"};
    for (int index = 0; index < 8; index++) {
        if (strcmp(key, names[index]) == 0) {
            return true;
        }
    }
    return false;
}

static int bounded(const Pairs *pairs, const char *key, int64_t low,
                   int64_t high, int64_t fallback, int64_t *out,
                   const char **error) {
    const char *text = lex_pair_get(pairs, key);
    if (text == NULL) {
        *out = fallback;
        return 1;
    }
    int64_t value = 0;
    if (!lex_parse_uint(text, &value)) {
        *error = "FORMAT";
        return 0;
    }
    if (value < low || value > high) {
        *error = "RANGE";
        return 0;
    }
    *out = value;
    return 1;
}

static int by_id(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    return strcmp(first->id, second->id);
}

static int by_priority(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (first->priority != second->priority) {
        return second->priority - first->priority;
    }
    if (first->start != second->start) {
        return first->start - second->start;
    }
    return strcmp(first->id, second->id);
}

static int by_start(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (first->start != second->start) {
        return first->start - second->start;
    }
    if (first->priority != second->priority) {
        return second->priority - first->priority;
    }
    return strcmp(first->id, second->id);
}

void srch_run_filter(const Task *tasks, int count, const Pairs *pairs) {
    for (int index = 0; index < pairs->count; index++) {
        if (!filter_key_allowed(pairs->items[index].key)) {
            printf("ERR ARG\n");
            return;
        }
    }
    const char *status = lex_pair_get(pairs, "status");
    if (status == NULL) {
        status = "ALL";
    }
    if (strcmp(status, "ALL") != 0 && strcmp(status, "PLANNED") != 0 &&
        strcmp(status, "DONE") != 0 && strcmp(status, "SKIPPED") != 0) {
        printf("ERR ARG\n");
        return;
    }
    int has_priority = lex_pair_has(pairs, "priority");
    int64_t priority = 0;
    int64_t pmin = 0;
    int64_t pmax = 0;
    int64_t low = 0;
    int64_t high = 0;
    int64_t limit = 0;
    const char *error = NULL;
    if (!bounded(pairs, "priority", MIN_PRIORITY, MAX_PRIORITY, -1, &priority,
                 &error) ||
        !bounded(pairs, "min_priority", MIN_PRIORITY, MAX_PRIORITY,
                 MIN_PRIORITY, &pmin, &error) ||
        !bounded(pairs, "max_priority", MIN_PRIORITY, MAX_PRIORITY,
                 MAX_PRIORITY, &pmax, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    if (pmin > pmax) {
        printf("ERR RANGE\n");
        return;
    }
    if (!bounded(pairs, "from", 0, MAX_START, 0, &low, &error) ||
        !bounded(pairs, "to", 0, MAX_START, MAX_START, &high, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    if (!bounded(pairs, "limit", 1, 10000, 10000, &limit, &error)) {
        printf("ERR %s\n", error);
        return;
    }
    const char *mode = lex_pair_get(pairs, "sort");
    if (mode == NULL) {
        mode = "start";
    }
    if (strcmp(mode, "start") != 0 && strcmp(mode, "priority") != 0 &&
        strcmp(mode, "id") != 0) {
        printf("ERR ARG\n");
        return;
    }
    Task matched[MAX_TASKS];
    int matched_count = 0;
    for (int index = 0; index < count; index++) {
        const Task *task = &tasks[index];
        if (strcmp(status, "ALL") != 0 &&
            strcmp(status, dom_state_name(task->status)) != 0) {
            continue;
        }
        if (has_priority && task->priority != priority) {
            continue;
        }
        if (task->priority < pmin || task->priority > pmax) {
            continue;
        }
        if (task->start < low || task->start > high) {
            continue;
        }
        matched[matched_count] = *task;
        matched_count++;
    }
    if (strcmp(mode, "priority") == 0) {
        qsort(matched, (size_t)matched_count, sizeof(Task), by_priority);
    } else if (strcmp(mode, "id") == 0) {
        qsort(matched, (size_t)matched_count, sizeof(Task), by_id);
    } else {
        qsort(matched, (size_t)matched_count, sizeof(Task), by_start);
    }
    int shown = matched_count;
    if (limit < shown) {
        shown = (int)limit;
    }
    printf("RESULT count=%d\n", shown);
    for (int index = 0; index < shown; index++) {
        const Task *task = &matched[index];
        printf("TASK id=%s title=%s priority=%d start=%d duration=%d status=%s\n",
               task->id, task->title, task->priority, task->start,
               task->duration, dom_state_name(task->status));
    }
    printf("END count=%d\n", shown);
}
