#include "app.h"

#define KIND_ADD 1
#define KIND_MOVE 2
#define KIND_LUM 3
#define MARK_LIMIT 1024

void history_init(History *history) {
    history->count = 0;
    history->capacity = 128;
    history->mark_count = 0;
    history->entries = malloc(sizeof(HistoryEntry) * (size_t)history->capacity);
}

void history_free(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

static bool history_reserve(History *history) {
    if (history->entries == NULL) {
        return false;
    }
    if (history->count >= history->capacity) {
        int next_capacity = history->capacity * 2;
        HistoryEntry *next = realloc(history->entries,
                                     sizeof(HistoryEntry) * (size_t)next_capacity);
        if (next == NULL) {
            return false;
        }
        history->entries = next;
        history->capacity = next_capacity;
    }
    return true;
}

void history_begin(History *history) {
    if (history->mark_count >= 1025) {
        return;
    }
    history->marks[history->mark_count] = history->count;
    history->mark_count++;
    if (history->mark_count > MARK_LIMIT) {
        int cut = history->marks[1];
        if (cut > 0) {
            memmove(history->entries, history->entries + cut,
                    sizeof(HistoryEntry) * (size_t)(history->count - cut));
            history->count -= cut;
        }
        int index = 1;
        while (index < history->mark_count) {
            history->marks[index - 1] = history->marks[index] - cut;
            index++;
        }
        history->mark_count--;
    }
}

void history_record_add(History *history, const char *fid) {
    if (!history_reserve(history)) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = KIND_ADD;
    strcpy(entry->fid, fid);
    entry->old_x = 0;
    entry->old_y = 0;
    entry->old_lum = 0;
    history->count++;
}

void history_record_move(History *history, const char *fid, int old_x, int old_y) {
    if (!history_reserve(history)) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = KIND_MOVE;
    strcpy(entry->fid, fid);
    entry->old_x = old_x;
    entry->old_y = old_y;
    entry->old_lum = 0;
    history->count++;
}

void history_record_lum(History *history, const char *fid, int old_lum) {
    if (!history_reserve(history)) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = KIND_LUM;
    strcpy(entry->fid, fid);
    entry->old_x = 0;
    entry->old_y = 0;
    entry->old_lum = old_lum;
    history->count++;
}

int history_undo(History *history, Store *store) {
    if (history->mark_count == 0) {
        return -1;
    }
    history->mark_count--;
    int cut = history->marks[history->mark_count];
    int replayed = 0;
    while (history->count > cut) {
        HistoryEntry entry = history->entries[history->count - 1];
        history->count--;
        replayed++;
        if (entry.kind == KIND_ADD) {
            store_erase(store, entry.fid);
            continue;
        }
        Frame *frame = store_find(store, entry.fid);
        if (frame == NULL) {
            continue;
        }
        if (entry.kind == KIND_MOVE) {
            frame->x = entry.old_x;
            frame->y = entry.old_y;
        } else if (entry.kind == KIND_LUM) {
            frame->lum = entry.old_lum;
        }
    }
    return replayed;
}
