#include "common.h"

static const Query *g_query = NULL;

int srch_decode_filter(const Fields *fields, Query *query) {
    static const char *allowed[] = {"status", "priority", "sort", "order", "top"};
    static const char *keys[] = {"id", "priority", "est", "deadline", "spent"};
    memset(query, 0, sizeof(*query));
    strcpy(query->sort_key, "id");
    strcpy(query->order, "asc");
    if (lex_unknown(fields, allowed, 5)) {
        return 0;
    }
    if (lex_has(fields, "status")) {
        const char *status = lex_get(fields, "status");
        query->has_status = 1;
        if (strcmp(status, "open") == 0) {
            query->status = STATUS_OPEN;
        } else if (strcmp(status, "planned") == 0) {
            query->status = STATUS_PLANNED;
        } else if (strcmp(status, "done") == 0) {
            query->status = STATUS_DONE;
        } else {
            return 0;
        }
    }
    if (lex_has(fields, "priority")) {
        query->has_priority = 1;
        if (!lex_int(lex_get(fields, "priority"), 1, 5, &query->priority)) {
            return 0;
        }
    }
    if (lex_has(fields, "sort")) {
        strncpy(query->sort_key, lex_get(fields, "sort"), 15);
    }
    if (lex_has(fields, "order")) {
        strncpy(query->order, lex_get(fields, "order"), 7);
    }
    int known = 0;
    for (int index = 0; index < 5; index++) {
        if (strcmp(query->sort_key, keys[index]) == 0) {
            known = 1;
            break;
        }
    }
    if (!known || (strcmp(query->order, "asc") != 0 && strcmp(query->order, "desc") != 0)) {
        return 0;
    }
    if (lex_has(fields, "top")) {
        query->has_top = 1;
        if (!lex_int(lex_get(fields, "top"), 1, 1000, &query->top)) {
            return 0;
        }
    }
    return 1;
}

static int64_t srch_number(const Task *task, const char *key) {
    if (strcmp(key, "priority") == 0) {
        return task->priority;
    }
    if (strcmp(key, "est") == 0) {
        return task->est;
    }
    if (strcmp(key, "deadline") == 0) {
        return task->deadline;
    }
    return task->spent;
}

static int srch_compare(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    int descending = strcmp(g_query->order, "desc") == 0;
    if (strcmp(g_query->sort_key, "id") == 0) {
        int cmp = strcmp(first->id, second->id);
        return descending ? -cmp : cmp;
    }
    int64_t a = srch_number(first, g_query->sort_key);
    int64_t b = srch_number(second, g_query->sort_key);
    if (a != b) {
        if (a < b) {
            return descending ? 1 : -1;
        }
        return descending ? -1 : 1;
    }
    return strcmp(first->id, second->id);
}

int srch_select(const Task *tasks, int count, const Query *query, Task *rows, int max) {
    int selected = 0;
    for (int index = 0; index < count && selected < max; index++) {
        const Task *task = &tasks[index];
        if (query->has_status && dom_status(task) != query->status) {
            continue;
        }
        if (query->has_priority && task->priority != query->priority) {
            continue;
        }
        dom_copy_task(&rows[selected], task);
        selected++;
    }
    g_query = query;
    qsort(rows, (size_t)selected, sizeof(Task), srch_compare);
    g_query = NULL;
    if (query->has_top && selected > query->top) {
        selected = (int)query->top;
    }
    return selected;
}
