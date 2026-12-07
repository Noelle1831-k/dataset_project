#include "app.h"

void history_init(History *history) {
    history->capacity = 64;
    history->count = 0;
    history->items = (Record *)malloc(sizeof(Record) * (size_t)history->capacity);
}

void history_free(History *history) {
    for (int index = 0; index < history->count; ++index) {
        record_free(&history->items[index]);
    }
    free(history->items);
    history->items = NULL;
    history->count = 0;
}

void history_push(History *history, const Record *record) {
    if (history->count >= history->capacity) {
        int next = history->capacity * 2;
        Record *grown = (Record *)realloc(history->items, sizeof(Record) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        history->items = grown;
        history->capacity = next;
    }
    history->items[history->count] = *record;
    history->count += 1;
}

int history_pop(History *history, Record *record) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    *record = history->items[history->count];
    return 1;
}

void apply_inverse(Store *store, const Record *record) {
    if (record->op == OP_ADD) {
        int index = store_find(store, record->id);
        if (index >= 0) {
            Entry removed;
            store_remove(store, index, &removed);
            entry_free(&removed);
        }
    } else if (record->op == OP_UPDATE) {
        store_put_clone(store, &record->prev);
    } else if (record->op == OP_DELETE) {
        store_put_clone(store, &record->prev);
    }
}

const char *op_name(int op) {
    if (op == OP_ADD) {
        return "ADD";
    }
    if (op == OP_UPDATE) {
        return "UPDATE";
    }
    return "DELETE";
}

void record_free(Record *record) {
    free(record->id);
    record->id = NULL;
    if (record->has_prev) {
        entry_free(&record->prev);
        record->has_prev = 0;
    }
}
