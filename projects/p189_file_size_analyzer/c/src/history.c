#include "app.h"

void history_init(History *hist) {
    hist->items = NULL;
    hist->count = 0;
    hist->cap = 0;
}

void history_free(History *hist) {
    free(hist->items);
    hist->items = NULL;
    hist->count = 0;
    hist->cap = 0;
}

int history_depth(const History *hist) {
    return hist->count;
}

void history_record(History *hist, const char *action, const char *fid,
                    long long size, const char *path) {
    if (hist->count >= hist->cap) {
        int next = hist->cap == 0 ? 8 : hist->cap * 2;
        Action *grown = (Action *)realloc(hist->items, sizeof(Action) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        hist->items = grown;
        hist->cap = next;
    }
    Action *slot = &hist->items[hist->count];
    memcpy(slot->action, action, strlen(action) + 1);
    memcpy(slot->id, fid, strlen(fid) + 1);
    slot->size = size;
    memcpy(slot->path, path, strlen(path) + 1);
    hist->count += 1;
}

int history_can_undo(const History *hist, long long steps) {
    return steps >= 0 && (long long)hist->count >= steps;
}

int history_undo(History *hist, Store *store, long long steps, Lines *out) {
    int applied = 0;
    if (!history_can_undo(hist, steps)) {
        return applied;
    }
    for (long long step = 0; step < steps; step += 1) {
        Action entry = hist->items[hist->count - 1];
        hist->count -= 1;
        if (strcmp(entry.action, "ADD") == 0) {
            Record removed;
            long long size = entry.size;
            if (store_remove(store, entry.id, &removed)) {
                size = removed.size;
            }
            lines_pushf(out, "ADD %s %lld", entry.id, size);
        } else if (strcmp(entry.action, "UPDATE") == 0) {
            long long previous = 0;
            long long size = 0;
            if (store_update_size(store, entry.id, entry.size, &previous)) {
                size = entry.size;
            }
            lines_pushf(out, "UPDATE %s %lld", entry.id, size);
        } else {
            store_restore(store, entry.id, entry.size, entry.path);
            lines_pushf(out, "DEL %s %lld", entry.id, entry.size);
        }
        applied += 1;
    }
    return applied;
}
