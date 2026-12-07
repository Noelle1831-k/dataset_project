#include "app.h"

static int history_reserve(History *history) {
    if (history->len >= MAX_HISTORY) {
        return 0;
    }
    if (history->len < history->cap) {
        return 1;
    }
    size_t next_cap = history->cap == 0 ? 16 : history->cap * 2;
    if (next_cap > MAX_HISTORY) {
        next_cap = MAX_HISTORY;
    }
    HistoryRec *grown = (HistoryRec *)realloc(history->items,
                                              sizeof(HistoryRec) * next_cap);
    if (grown == NULL) {
        return 0;
    }
    history->items = grown;
    history->cap = next_cap;
    return 1;
}

int history_init(History *history) {
    history->len = 0;
    history->cap = 16;
    history->items = (HistoryRec *)malloc(sizeof(HistoryRec) * history->cap);
    return history->items != NULL;
}

void history_free(History *history) {
    size_t index = 0;
    while (index < history->len) {
        if (history->items[index].kind == 3) {
            series_free(history->items[index].deleted);
        }
        index += 1;
    }
    free(history->items);
    history->items = NULL;
    history->len = 0;
    history->cap = 0;
}

int history_push_create(History *history, int id) {
    if (!history_reserve(history)) {
        return 0;
    }
    HistoryRec *record = &history->items[history->len];
    record->kind = 1;
    record->id = id;
    record->pos = 0;
    record->old_value = 0;
    record->old_len = 0;
    record->deleted = NULL;
    history->len += 1;
    return 1;
}

int history_push_set(History *history, int id, const SetInfo *info) {
    if (!history_reserve(history)) {
        return 0;
    }
    HistoryRec *record = &history->items[history->len];
    record->kind = 2;
    record->id = id;
    record->pos = (size_t)info->pos;
    record->old_value = info->old_value;
    record->old_len = info->old_len;
    record->deleted = NULL;
    history->len += 1;
    return 1;
}

int history_push_delete(History *history, Series *series) {
    if (!history_reserve(history)) {
        return 0;
    }
    HistoryRec *record = &history->items[history->len];
    record->kind = 3;
    record->id = series->id;
    record->pos = 0;
    record->old_value = 0;
    record->old_len = 0;
    record->deleted = series;
    history->len += 1;
    return 1;
}

bool history_undo(History *history, Store *store, char *error, size_t *count) {
    if (history->len == 0) {
        strcpy(error, "EMPTY_HISTORY");
        *count = 0;
        return false;
    }
    HistoryRec record = history->items[history->len - 1];
    history->len -= 1;
    if (record.kind == 1) {
        store_erase(store, record.id);
    } else if (record.kind == 2) {
        Series *series = store_find(store, record.id);
        if (series == NULL) {
            strcpy(error, "NOT_FOUND");
            *count = 0;
            return false;
        }
        if (record.pos == record.old_len) {
            if (series->len > record.old_len) {
                series->len -= 1;
            }
        } else {
            series->values[record.pos] = record.old_value;
        }
    } else {
        if (!store_restore(store, record.deleted)) {
            series_free(record.deleted);
            strcpy(error, "LIMIT");
            *count = 0;
            return false;
        }
    }
    *count = store->len;
    return true;
}
