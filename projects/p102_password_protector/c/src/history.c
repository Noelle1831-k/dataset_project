#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->size = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    free(history->items);
    history->items = NULL;
    history->size = 0;
    history->capacity = 0;
}

bool history_record(History *history, int id, const Entry *before) {
    if (history->size >= history->capacity) {
        int next_capacity = history->capacity == 0 ? 8 : history->capacity * 2;
        HistoryRecord *grown = (HistoryRecord *)realloc(history->items,
            (size_t)next_capacity * sizeof(HistoryRecord));
        if (grown == NULL) {
            return false;
        }
        history->items = grown;
        history->capacity = next_capacity;
    }
    HistoryRecord *record = &history->items[history->size];
    record->id = id;
    record->had_before = before != NULL;
    if (before != NULL) {
        entry_copy(&record->before, before);
    }
    history->size += 1;
    return true;
}

bool history_pop(History *history, HistoryRecord *out) {
    if (history->size == 0) {
        return false;
    }
    history->size -= 1;
    *out = history->items[history->size];
    return true;
}

void rollback(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
              int count, char *out, size_t cap) {
    if (count > 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int requested = 1;
    if (count == 2 && !parse_int_token(tokens[1], 1, MAX_ID, &requested)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int applied = 0;
    while (applied < requested) {
        HistoryRecord record;
        if (!history_pop(history, &record)) {
            break;
        }
        if (record.had_before) {
            vault_put(vault, &record.before);
        } else {
            vault_remove(vault, record.id);
        }
        applied += 1;
    }
    if (applied == 0) {
        snprintf(out, cap, "ERR NO_HISTORY");
        return;
    }
    snprintf(out, cap, "OK UNDO %d", applied);
}
