#include "app.h"

void format_task(const Task *task, int today, char *out, size_t capacity) {
    snprintf(out, capacity, "TASK %d %d %d %d %d %d %s",
        task->tid, task->deadline, task->priority, task->effort,
        task->progress, task->done_day, task_status(task, today));
}

static void add_list(Result *result, const Task *tasks, int count, int today) {
    result_add(result, "LIST %d", count);
    for (int i = 0; i < count; i += 1) {
        char line[LINE_TEXT];
        format_task(&tasks[i], today, line, sizeof(line));
        result_add(result, "%s", line);
    }
}

static int compare_active(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (a->deadline != b->deadline) {
        return a->deadline - b->deadline;
    }
    if (a->priority != b->priority) {
        return b->priority - a->priority;
    }
    return a->tid - b->tid;
}

void report_all(Store *store, Result *result) {
    Task ordered[MAX_TASKS];
    store_ordered(store, ordered);
    add_list(result, ordered, store_count(store), store->today);
}

void report_open(Store *store, Result *result) {
    Task tasks[MAX_TASKS];
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(task_status(&store->tasks[i], store->today), "OPEN") == 0) {
            tasks[count] = store->tasks[i];
            count += 1;
        }
    }
    qsort(tasks, (size_t)count, sizeof(Task), compare_active);
    add_list(result, tasks, count, store->today);
}

void report_done(Store *store, Result *result) {
    Task ordered[MAX_TASKS];
    Task tasks[MAX_TASKS];
    int count = 0;
    store_ordered(store, ordered);
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(task_status(&ordered[i], store->today), "DONE") == 0) {
            tasks[count] = ordered[i];
            count += 1;
        }
    }
    add_list(result, tasks, count, store->today);
}

void report_overdue(Store *store, Result *result) {
    Task tasks[MAX_TASKS];
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(task_status(&store->tasks[i], store->today), "OVERDUE") == 0) {
            tasks[count] = store->tasks[i];
            count += 1;
        }
    }
    qsort(tasks, (size_t)count, sizeof(Task), compare_active);
    add_list(result, tasks, count, store->today);
}

void report_due(Store *store, char tokens[][TOKEN_MAX], int token_count,
        Result *result) {
    if (token_count != 1) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long cutoff = 0;
    if (!parse_bounded(tokens[0], 0, DAY_LIMIT, &cutoff)) {
        result_add(result, "ERR RANGE");
        return;
    }
    Task tasks[MAX_TASKS];
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(task_status(&store->tasks[i], store->today), "DONE") != 0 &&
                store->tasks[i].deadline <= cutoff) {
            tasks[count] = store->tasks[i];
            count += 1;
        }
    }
    qsort(tasks, (size_t)count, sizeof(Task), compare_active);
    add_list(result, tasks, count, store->today);
}

void report_task(Store *store, char tokens[][TOKEN_MAX], int token_count,
        Result *result) {
    if (token_count != 1) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    long long tid = 0;
    if (!parse_bounded(tokens[0], 1, 1000000, &tid)) {
        result_add(result, "ERR RANGE");
        return;
    }
    Task *task = store_get(store, (int)tid);
    if (task == NULL) {
        result_add(result, "ERR NO_TASK");
        return;
    }
    char line[LINE_TEXT];
    format_task(task, store->today, line, sizeof(line));
    result_add(result, "%s", line);
}
