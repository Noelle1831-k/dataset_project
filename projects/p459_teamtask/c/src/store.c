#include "app.h"

void init_store(Store *store) {
    store->task_count = 0;
    store->member_count = 0;
    store->history_count = 0;
    store->now = 0;
    store->seq = 0;
}

int task_index(Store *store, const char *tid) {
    int i = 0;
    while (i < store->task_count) {
        if (strcmp(store->tasks[i].id, tid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int member_index(Store *store, const char *mid) {
    int i = 0;
    while (i < store->member_count) {
        if (strcmp(store->members[i].id, mid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Task *find_task(Store *store, const char *tid) {
    int index = task_index(store, tid);
    if (index < 0) {
        return NULL;
    }
    return &store->tasks[index];
}

Member *find_member(Store *store, const char *mid) {
    int index = member_index(store, mid);
    if (index < 0) {
        return NULL;
    }
    return &store->members[index];
}

void copy_task(Task *dst, const Task *src) {
    copy_text(dst->id, ID_MAX, src->id);
    copy_text(dst->title, TITLE_MAX, src->title);
    copy_text(dst->assignee, ID_MAX, src->assignee);
    dst->priority = src->priority;
    dst->deadline = src->deadline;
    dst->estimate = src->estimate;
    dst->logged = src->logged;
    copy_text(dst->status, 8, src->status);
}

int progress_of(const Task *task) {
    if (task->estimate <= 0) {
        return 0;
    }
    int value = (task->logged * 100) / task->estimate;
    if (value > 100) {
        return 100;
    }
    return value;
}

void remove_task_at(Store *store, int index) {
    int i = index;
    while (i + 1 < store->task_count) {
        store->tasks[i] = store->tasks[i + 1];
        i += 1;
    }
    store->task_count -= 1;
}

void remove_member_at(Store *store, int index) {
    int i = index;
    while (i + 1 < store->member_count) {
        store->members[i] = store->members[i + 1];
        i += 1;
    }
    store->member_count -= 1;
}

