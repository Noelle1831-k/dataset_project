#include "app.h"

void history_init(History *history) {
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

static void history_push(History *history, HistoryEntry entry) {
    if (history->count >= history->capacity) {
        int next = history->capacity == 0 ? 16 : history->capacity * 2;
        HistoryEntry *grown = realloc(history->entries,
                                      (size_t)next * sizeof(HistoryEntry));
        if (grown == NULL) {
            return;
        }
        history->entries = grown;
        history->capacity = next;
    }
    history->entries[history->count] = entry;
    history->count += 1;
}

static HistoryEntry entry_from(int kind, const Exercise *item) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = item->id;
    entry.note = item->note;
    entry.interval = item->interval;
    entry.difficulty = item->difficulty;
    entry.attempts = item->attempts;
    entry.correct = item->correct;
    return entry;
}

void history_record_add(History *history, int id) {
    HistoryEntry entry = {1, id, 0, 0, 0, 0, 0};
    history_push(history, entry);
}

void history_record_answer(History *history, const Exercise *item) {
    history_push(history, entry_from(2, item));
}

void history_record_update(History *history, const Exercise *item) {
    history_push(history, entry_from(3, item));
}

void history_record_delete(History *history, const Exercise *item) {
    history_push(history, entry_from(4, item));
}

int history_undo(Store *store, History *history) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    HistoryEntry entry = history->entries[history->count];
    if (entry.kind == 1) {
        store_remove(store, entry.id);
    } else if (entry.kind == 2) {
        Exercise *item = store_get(store, entry.id);
        if (item != NULL) {
            item->attempts = entry.attempts;
            item->correct = entry.correct;
        }
    } else if (entry.kind == 3) {
        Exercise *item = store_get(store, entry.id);
        if (item != NULL) {
            item->note = entry.note;
            item->interval = entry.interval;
            item->difficulty = entry.difficulty;
            item->attempts = entry.attempts;
            item->correct = entry.correct;
        }
    } else {
        Exercise restored = {entry.id, entry.note, entry.interval,
                             entry.difficulty, entry.attempts, entry.correct};
        store_add(store, &restored);
    }
    return 1;
}
