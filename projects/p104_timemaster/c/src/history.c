#include "app.h"

void record_action(Store *db, const Record *entry) {
    if (db->history_len >= MAX_HISTORY) {
        int index = 1;
        while (index < MAX_HISTORY) {
            db->history[index - 1] = db->history[index];
            index += 1;
        }
        db->history_len = MAX_HISTORY - 1;
    }
    db->history[db->history_len] = *entry;
    db->history_len += 1;
}

int history_size(Store *db) {
    return db->history_len;
}

int projected_count(Store *db, int count) {
    int total = task_count(db);
    int index = db->history_len - 1;
    int steps = 0;
    while (steps < count && index >= 0) {
        const char *kind = db->history[index].kind;
        if (strcmp(kind, "ADD") == 0) {
            total -= 1;
        } else if (strcmp(kind, "DEL") == 0) {
            total += 1;
        }
        if (total > MAX_TASKS) {
            return -1;
        }
        index -= 1;
        steps += 1;
    }
    return total;
}

void apply_inverse(Store *db, const Record *entry) {
    if (strcmp(entry->kind, "ADD") == 0) {
        remove_task(db, entry->id);
        return;
    }
    if (strcmp(entry->kind, "UPDATE") == 0) {
        Task *task = find_task(db, entry->id);
        if (task == NULL) {
            return;
        }
        task->priority = entry->prev.priority;
        task->duration = entry->prev.duration;
        task->slot = entry->prev.slot;
        return;
    }
    if (strcmp(entry->kind, "DEL") == 0) {
        insert_task(db, &entry->prev);
    }
}

const char *undo_actions(Store *db, int count, int *done) {
    *done = 0;
    if (count < 1 || count > history_size(db)) {
        return "RANGE";
    }
    if (projected_count(db, count) < 0) {
        return "FULL";
    }
    while (*done < count) {
        Record entry = db->history[db->history_len - 1];
        db->history_len -= 1;
        apply_inverse(db, &entry);
        *done += 1;
    }
    return NULL;
}
