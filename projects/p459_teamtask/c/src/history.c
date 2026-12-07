#include "app.h"

void record_add(Store *store, int kind, const char *id) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    UndoEntry *entry = &store->history[store->history_count];
    entry->kind = kind;
    copy_text(entry->id, ID_MAX, id);
    memset(&entry->prev, 0, sizeof(Task));
    store->history_count += 1;
}

void record_prev(Store *store, int kind, const char *id, const Task *prev) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    UndoEntry *entry = &store->history[store->history_count];
    entry->kind = kind;
    copy_text(entry->id, ID_MAX, id);
    copy_task(&entry->prev, prev);
    store->history_count += 1;
}

void undo(Store *store, char *out) {
    if (store->history_count == 0) {
        copy_text(out, OUT_MAX, "ERR EMPTY");
        return;
    }
    store->history_count -= 1;
    UndoEntry *entry = &store->history[store->history_count];
    if (entry->kind == KIND_TASK_ADD) {
        int index = task_index(store, entry->id);
        if (index >= 0) {
            remove_task_at(store, index);
        }
    } else if (entry->kind == KIND_MEMBER_ADD) {
        int index = member_index(store, entry->id);
        if (index >= 0) {
            remove_member_at(store, index);
        }
    } else {
        int index = task_index(store, entry->id);
        if (index >= 0) {
            copy_task(&store->tasks[index], &entry->prev);
        } else if (store->task_count < MAX_TASKS) {
            copy_task(&store->tasks[store->task_count], &entry->prev);
            store->task_count += 1;
        }
    }
    copy_text(out, OUT_MAX, "OK UNDO ");
    append_int(out, OUT_MAX, store->history_count);
}
