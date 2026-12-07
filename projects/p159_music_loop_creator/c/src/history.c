#include "app.h"

static void append_record(History *history, const UndoRecord *record) {
    if (history->count >= MAX_UNDO) {
        memmove(&history->items[0], &history->items[1],
                sizeof(UndoRecord) * (size_t)(MAX_UNDO - 1));
        history->count = MAX_UNDO - 1;
    }
    history->items[history->count] = *record;
    history->count++;
}

void history_init(History *history) {
    history->count = 0;
}

void push_remove(History *history, const char *id) {
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = UNDO_REMOVE;
    snprintf(record.id, MAX_ID, "%s", id);
    append_record(history, &record);
}

void push_restore(History *history, const Track *track) {
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = UNDO_RESTORE;
    record.track = *track;
    append_record(history, &record);
}

void push_tempo(History *history, int tempo) {
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = UNDO_TEMPO;
    record.tempo = tempo;
    append_record(history, &record);
}

int undo_steps(History *history, Store *store, int steps) {
    int applied = 0;
    while (applied < steps && history->count > 0) {
        UndoRecord *record = &history->items[history->count - 1];
        history->count--;
        if (record->kind == UNDO_REMOVE) {
            store_remove(store, record->id);
        } else if (record->kind == UNDO_RESTORE) {
            store_put(store, &record->track);
        } else {
            store->tempo = record->tempo;
        }
        applied++;
    }
    return applied;
}
