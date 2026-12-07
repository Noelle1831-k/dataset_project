#include "app.h"

static void push_entry(History *history, const Undo *entry) {
    if (history->count >= MAX_HISTORY) {
        for (int index = 0; index + 1 < history->count; index += 1) {
            history->entries[index] = history->entries[index + 1];
        }
        history->count -= 1;
    }
    history->entries[history->count] = *entry;
    history->count += 1;
}

void history_init(History *history) {
    history->count = 0;
}

void record_def(History *history, const char *id) {
    Undo entry;
    strcpy(entry.kind, "DEF");
    strcpy(entry.id, id);
    entry.prev = 0;
    entry.zoom = 0;
    entry.pan = 0;
    entry.rot = 0;
    push_entry(history, &entry);
}

void record_push(History *history, const char *id, int prev) {
    Undo entry;
    strcpy(entry.kind, "PUSH");
    strcpy(entry.id, id);
    entry.prev = prev;
    entry.zoom = 0;
    entry.pan = 0;
    entry.rot = 0;
    push_entry(history, &entry);
}

void record_view(History *history, const char *id, int zoom, int pan, int rot) {
    Undo entry;
    strcpy(entry.kind, "VIEW");
    strcpy(entry.id, id);
    entry.prev = 0;
    entry.zoom = zoom;
    entry.pan = pan;
    entry.rot = rot;
    push_entry(history, &entry);
}

void record_drop(History *history, const Track *track) {
    Undo entry;
    strcpy(entry.kind, "DROP");
    strcpy(entry.id, track->id);
    entry.prev = 0;
    entry.zoom = 0;
    entry.pan = 0;
    entry.rot = 0;
    entry.snapshot = *track;
    push_entry(history, &entry);
}

void undo(Store *store, History *history, char *out) {
    if (history->count == 0) {
        snprintf(out, OUT_LEN, "ERR HISTORY_EMPTY");
        return;
    }
    history->count -= 1;
    Undo *entry = &history->entries[history->count];
    if (strcmp(entry->kind, "DEF") == 0) {
        store_drop(store, entry->id);
    } else if (strcmp(entry->kind, "PUSH") == 0) {
        Track *track = store_find(store, entry->id);
        if (track != NULL && entry->prev <= track->count) {
            track->count = entry->prev;
        }
    } else if (strcmp(entry->kind, "VIEW") == 0) {
        Track *track = store_find(store, entry->id);
        if (track != NULL) {
            track->zoom = entry->zoom;
            track->pan = entry->pan;
            track->rot = entry->rot;
        }
    } else {
        store_add(store, &entry->snapshot);
    }
    snprintf(out, OUT_LEN, "OK UNDO %s %s", entry->kind, entry->id);
}
