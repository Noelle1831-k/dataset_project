#include "app.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

const char *status_name(int status) {
    if (status == STATUS_DONE) {
        return "DONE";
    }
    if (status == STATUS_ACTIVE) {
        return "ACTIVE";
    }
    return "PENDING";
}

void store_reset(Store *store, long long budget) {
    store->budget = budget;
    store->spent = 0;
    store->day = 0;
    store->member_count = 0;
    store->task_count = 0;
}

Member *store_find_member(Store *store, const char *ident) {
    int index = 0;
    while (index < store->member_count) {
        if (strcmp(store->members[index].ident, ident) == 0) {
            return &store->members[index];
        }
        index += 1;
    }
    return NULL;
}

Task *store_find_task(Store *store, const char *ident) {
    int index = 0;
    while (index < store->task_count) {
        if (strcmp(store->tasks[index].ident, ident) == 0) {
            return &store->tasks[index];
        }
        index += 1;
    }
    return NULL;
}

Member *store_add_member(Store *store, const char *ident, const char *skill, int rate) {
    if (store->member_count >= MAX_MEMBERS) {
        return NULL;
    }
    Member *slot = &store->members[store->member_count];
    snprintf(slot->ident, ID_LEN, "%s", ident);
    snprintf(slot->skill, ID_LEN, "%s", skill);
    slot->rate = rate;
    slot->busy = 0;
    slot->task[0] = '\0';
    slot->completed = 0;
    store->member_count += 1;
    return slot;
}

Task *store_add_task(Store *store, const char *ident, const char *skill, int duration, int priority, const char *dep) {
    if (store->task_count >= MAX_TASKS) {
        return NULL;
    }
    Task *slot = &store->tasks[store->task_count];
    snprintf(slot->ident, ID_LEN, "%s", ident);
    snprintf(slot->skill, ID_LEN, "%s", skill);
    slot->duration = duration;
    slot->priority = priority;
    snprintf(slot->dep, ID_LEN, "%s", dep);
    slot->status = STATUS_PENDING;
    slot->member[0] = '\0';
    slot->cost = 0;
    store->task_count += 1;
    return slot;
}

void store_drop_member(Store *store, const char *ident) {
    int index = 0;
    while (index < store->member_count) {
        if (strcmp(store->members[index].ident, ident) == 0) {
            int shift = index;
            while (shift + 1 < store->member_count) {
                store->members[shift] = store->members[shift + 1];
                shift += 1;
            }
            store->member_count -= 1;
            return;
        }
        index += 1;
    }
}

void store_drop_task(Store *store, const char *ident) {
    int index = 0;
    while (index < store->task_count) {
        if (strcmp(store->tasks[index].ident, ident) == 0) {
            int shift = index;
            while (shift + 1 < store->task_count) {
                store->tasks[shift] = store->tasks[shift + 1];
                shift += 1;
            }
            store->task_count -= 1;
            return;
        }
        index += 1;
    }
}

bool store_dep_done(const Store *store, const Task *task) {
    if (task->dep[0] == '\0') {
        return true;
    }
    int index = 0;
    while (index < store->task_count) {
        const Task *parent = &store->tasks[index];
        if (strcmp(parent->ident, task->dep) == 0) {
            return parent->status == STATUS_DONE;
        }
        index += 1;
    }
    return false;
}

long long store_remaining(const Store *store) {
    return store->budget - store->spent;
}
