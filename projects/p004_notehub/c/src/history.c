#include "app.h"

void history_init(History *history, int limit) {
    int initial = limit < 8 ? limit : 8;
    if (initial < 1) {
        initial = 1;
    }
    history->records = (HistoryRecord *)calloc((size_t)initial,
                                               sizeof(HistoryRecord));
    history->count = 0;
    history->capacity = history->records == NULL ? 0 : initial;
    history->limit = limit;
}

void history_destroy(History *history) {
    int index = 0;
    while (index < history->count) {
        free(history->records[index].changes);
        history->records[index].changes = NULL;
        index += 1;
    }
    free(history->records);
    history->records = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_remember(History *history, const HistoryRecord *record) {
    HistoryRecord *grown;
    int next_capacity;
    if (history->records == NULL || history->limit <= 0) {
        return;
    }
    if (history->count >= history->limit) {
        free(history->records[0].changes);
        memmove(&history->records[0], &history->records[1],
                sizeof(HistoryRecord) * (size_t)(history->count - 1));
        history->count -= 1;
    }
    if (history->count >= history->capacity) {
        next_capacity = history->capacity * 2;
        if (next_capacity > history->limit) {
            next_capacity = history->limit;
        }
        grown = (HistoryRecord *)realloc(
            history->records, sizeof(HistoryRecord) * (size_t)next_capacity);
        if (grown == NULL) {
            free(record->changes);
            return;
        }
        history->records = grown;
        history->capacity = next_capacity;
    }
    history->records[history->count] = *record;
    history->count += 1;
}

int history_empty(const History *history) {
    return history->count == 0;
}

void history_undo(Store *store, History *history, char *out, size_t cap) {
    HistoryRecord record;
    int index = 0;
    Note discarded;
    if (history_empty(history)) {
        snprintf(out, cap, "ERR NO_HISTORY");
        return;
    }
    history->count -= 1;
    record = history->records[history->count];
    if (strcmp(record.kind, "ADD") == 0) {
        store_remove(store, record.id, &discarded);
    } else if (strcmp(record.kind, "UPDATE") == 0) {
        Note *note = store_get(store, record.id);
        if (note != NULL) {
            note->score = record.old_score;
            note->lines = record.old_lines;
        }
    } else if (strcmp(record.kind, "DEL") == 0) {
        store_add(store, &record.snapshot);
    } else if (strcmp(record.kind, "BATCH") == 0) {
        while (index < record.change_count) {
            Note *note = store_get(store, record.changes[index].id);
            if (note != NULL) {
                note->score = record.changes[index].old_score;
            }
            index += 1;
        }
    }
    snprintf(out, cap, "OK UNDO %s %s", record.kind, record.id);
    free(record.changes);
    record.changes = NULL;
}
