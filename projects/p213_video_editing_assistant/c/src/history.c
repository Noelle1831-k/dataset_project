#include "app.h"

void history_init(History *history) {
    history->capacity = 16;
    history->count = 0;
    history->stack = (Snapshot *)malloc(history->capacity * sizeof(Snapshot));
    if (history->stack == NULL) {
        history->capacity = 0;
    }
}

void history_free(History *history) {
    free(history->stack);
    history->stack = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_push(History *history, const char *op, const char *id,
                  const Item *previous) {
    if (history->count >= history->capacity) {
        size_t next = history->capacity == 0 ? 16 : history->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(history->stack, next * sizeof(Snapshot));
        if (grown == NULL) {
            return;
        }
        history->stack = grown;
        history->capacity = next;
    }
    Snapshot *snapshot = &history->stack[history->count];
    snprintf(snapshot->op, sizeof(snapshot->op), "%s", op);
    snprintf(snapshot->id, sizeof(snapshot->id), "%s", id);
    if (previous == NULL) {
        snapshot->has_previous = false;
        memset(&snapshot->previous, 0, sizeof(Item));
    } else {
        snapshot->has_previous = true;
        snapshot->previous = *previous;
    }
    history->count += 1;
}

int history_pop(History *history, Snapshot *out) {
    if (history->count == 0) {
        return 0;
    }
    *out = history->stack[history->count - 1];
    history->count -= 1;
    return 1;
}
