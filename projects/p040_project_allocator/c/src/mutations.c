#include "app.h"

#include <stddef.h>
#include <string.h>

const char *mut_add_member(Store *store, const char *ident, const char *skill, int rate) {
    if (store_find_member(store, ident) != NULL) {
        return "DUP";
    }
    if (store_add_member(store, ident, skill, rate) == NULL) {
        return "ARG";
    }
    return NULL;
}

const char *mut_add_task(Store *store, const char *ident, const char *skill, int duration, int priority, const char *dep) {
    if (store_find_task(store, ident) != NULL) {
        return "DUP";
    }
    if (strcmp(dep, "-") != 0 && store_find_task(store, dep) == NULL) {
        return "NOTFOUND";
    }
    if (store_add_task(store, ident, skill, duration, priority, strcmp(dep, "-") == 0 ? "" : dep) == NULL) {
        return "ARG";
    }
    return NULL;
}

const char *mut_assign(Store *store, const char *task_id, const char *member_id) {
    Task *task = store_find_task(store, task_id);
    Member *member = store_find_member(store, member_id);
    if (task == NULL || member == NULL) {
        return "NOTFOUND";
    }
    if (task->status != STATUS_PENDING) {
        return "STATE";
    }
    if (task->member[0] != '\0') {
        return "STATE";
    }
    if (member->busy) {
        return "BUSY";
    }
    if (strcmp(member->skill, task->skill) != 0) {
        return "SKILL";
    }
    snprintf(task->member, ID_LEN, "%s", member_id);
    member->busy = 1;
    snprintf(member->task, ID_LEN, "%s", task_id);
    return NULL;
}

const char *mut_start(Store *store, const char *task_id) {
    Task *task = store_find_task(store, task_id);
    if (task == NULL) {
        return "NOTFOUND";
    }
    if (task->status != STATUS_PENDING || task->member[0] == '\0') {
        return "STATE";
    }
    Member *member = store_find_member(store, task->member);
    if (member == NULL) {
        return "NOTFOUND";
    }
    if (!store_dep_done(store, task)) {
        return "DEP";
    }
    long long cost = (long long)member->rate * task->duration;
    if (cost > store_remaining(store)) {
        return "BUDGET";
    }
    task->status = STATUS_ACTIVE;
    task->cost = cost;
    store->spent += cost;
    store->day += task->duration;
    return NULL;
}

const char *mut_complete(Store *store, const char *task_id) {
    Task *task = store_find_task(store, task_id);
    if (task == NULL) {
        return "NOTFOUND";
    }
    if (task->status != STATUS_ACTIVE) {
        return "STATE";
    }
    Member *member = store_find_member(store, task->member);
    if (member == NULL) {
        return "NOTFOUND";
    }
    task->status = STATUS_DONE;
    member->busy = 0;
    member->task[0] = '\0';
    member->completed += 1;
    return NULL;
}
