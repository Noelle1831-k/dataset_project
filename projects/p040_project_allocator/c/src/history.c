#include "app.h"

#include <stddef.h>
#include <string.h>

#define KIND_ADD_MEMBER 0
#define KIND_ADD_TASK 1
#define KIND_ASSIGN 2
#define KIND_START 3
#define KIND_COMPLETE 4

static Entry *history_push(History *history, int kind) {
    if (history->count >= MAX_ENTRIES) {
        return NULL;
    }
    Entry *entry = &history->entries[history->count];
    entry->kind = kind;
    entry->id[0] = '\0';
    entry->task[0] = '\0';
    entry->member[0] = '\0';
    entry->cost = 0;
    entry->day = 0;
    history->count += 1;
    return entry;
}

static void copy_id(char *target, const char *source) {
    snprintf(target, ID_LEN, "%s", source);
}

void history_clear(History *history) {
    history->count = 0;
}

void history_add_member(History *history, const char *ident) {
    Entry *entry = history_push(history, KIND_ADD_MEMBER);
    if (entry != NULL) {
        copy_id(entry->id, ident);
    }
}

void history_add_task(History *history, const char *ident) {
    Entry *entry = history_push(history, KIND_ADD_TASK);
    if (entry != NULL) {
        copy_id(entry->id, ident);
    }
}

void history_assign(History *history, const char *task_id, const char *member_id) {
    Entry *entry = history_push(history, KIND_ASSIGN);
    if (entry != NULL) {
        copy_id(entry->task, task_id);
        copy_id(entry->member, member_id);
    }
}

void history_start(History *history, const char *task_id, const char *member_id, long long cost, long long day) {
    Entry *entry = history_push(history, KIND_START);
    if (entry != NULL) {
        copy_id(entry->task, task_id);
        copy_id(entry->member, member_id);
        entry->cost = cost;
        entry->day = day;
    }
}

void history_complete(History *history, const char *task_id, const char *member_id) {
    Entry *entry = history_push(history, KIND_COMPLETE);
    if (entry != NULL) {
        copy_id(entry->task, task_id);
        copy_id(entry->member, member_id);
    }
}

const char *history_undo(Store *store, History *history) {
    if (history->count == 0) {
        return "HISTORY";
    }
    history->count -= 1;
    Entry *entry = &history->entries[history->count];
    if (entry->kind == KIND_ADD_MEMBER) {
        store_drop_member(store, entry->id);
    } else if (entry->kind == KIND_ADD_TASK) {
        store_drop_task(store, entry->id);
    } else if (entry->kind == KIND_ASSIGN) {
        Task *task = store_find_task(store, entry->task);
        Member *member = store_find_member(store, entry->member);
        if (task != NULL) {
            task->member[0] = '\0';
        }
        if (member != NULL) {
            member->busy = 0;
            member->task[0] = '\0';
        }
    } else if (entry->kind == KIND_START) {
        Task *task = store_find_task(store, entry->task);
        if (task != NULL) {
            task->status = STATUS_PENDING;
            task->cost = 0;
        }
        store->spent -= entry->cost;
        store->day -= entry->day;
    } else if (entry->kind == KIND_COMPLETE) {
        Task *task = store_find_task(store, entry->task);
        Member *member = store_find_member(store, entry->member);
        if (task != NULL) {
            task->status = STATUS_ACTIVE;
        }
        if (member != NULL) {
            member->busy = 1;
            copy_id(member->task, entry->task);
            member->completed -= 1;
        }
    }
    return NULL;
}
