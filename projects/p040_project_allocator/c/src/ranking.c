#include "app.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int task_before(const void *left_raw, const void *right_raw) {
    const Task *left = *(const Task *const *)left_raw;
    const Task *right = *(const Task *const *)right_raw;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    return strcmp(left->ident, right->ident);
}

static int member_before(const void *left_raw, const void *right_raw) {
    const Member *left = *(const Member *const *)left_raw;
    const Member *right = *(const Member *const *)right_raw;
    if (left->completed != right->completed) {
        return left->completed > right->completed ? -1 : 1;
    }
    if (left->rate != right->rate) {
        return left->rate < right->rate ? -1 : 1;
    }
    return strcmp(left->ident, right->ident);
}

static const char *rank_tasks(Store *store, int limit) {
    Task *picks[MAX_TASKS];
    int count = 0;
    int index = 0;
    while (index < store->task_count) {
        Task *task = &store->tasks[index];
        if (task->status != STATUS_DONE) {
            picks[count] = task;
            count += 1;
        }
        index += 1;
    }
    qsort(picks, (size_t)count, sizeof(Task *), task_before);
    if (limit < count) {
        count = limit;
    }
    printf("RANK TASKS %d\n", count);
    index = 0;
    while (index < count) {
        printf("%s %d %d\n", picks[index]->ident, picks[index]->priority, picks[index]->duration);
        index += 1;
    }
    return NULL;
}

static const char *rank_members(Store *store, int limit) {
    Member *picks[MAX_MEMBERS];
    int count = 0;
    int index = 0;
    while (index < store->member_count) {
        picks[count] = &store->members[index];
        count += 1;
        index += 1;
    }
    qsort(picks, (size_t)count, sizeof(Member *), member_before);
    if (limit < count) {
        count = limit;
    }
    printf("RANK MEMBERS %d\n", count);
    index = 0;
    while (index < count) {
        printf("%s %d %d\n", picks[index]->ident, picks[index]->completed, picks[index]->rate);
        index += 1;
    }
    return NULL;
}

const char *rank_dispatch(Store *store, const char *kind, int limit) {
    if (limit < 0) {
        return "ARG";
    }
    if (strcmp(kind, "TASKS") == 0) {
        return rank_tasks(store, limit);
    }
    if (strcmp(kind, "MEMBERS") == 0) {
        return rank_members(store, limit);
    }
    return "SYNTAX";
}
