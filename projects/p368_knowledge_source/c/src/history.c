#include "app.h"

void history_init(History *history) {
    history->limit = HISTORY_LIMIT;
    history->size = 0;
}

bool history_record(History *history, const Store *store, const char *action) {
    Store *snapshot = (Store *)malloc(sizeof(Store));
    if (snapshot == NULL) {
        return false;
    }
    *snapshot = *store;
    if (history->size >= history->limit) {
        free(history->frames[0].data);
        for (int index = 0; index + 1 < history->size; index += 1) {
            history->frames[index] = history->frames[index + 1];
        }
        history->size -= 1;
    }
    history->frames[history->size].data = snapshot;
    snprintf(history->frames[history->size].action, MAX_ACTION, "%s", action);
    history->size += 1;
    return true;
}

bool history_undo(History *history, Store *store, char *action, size_t capacity) {
    if (history->size == 0) {
        return false;
    }
    history->size -= 1;
    HistoryFrame *frame = &history->frames[history->size];
    *store = *frame->data;
    snprintf(action, capacity, "%s", frame->action);
    free(frame->data);
    frame->data = NULL;
    return true;
}

int history_size(const History *history) {
    return history->size;
}

void history_clear(History *history) {
    for (int index = 0; index < history->size; index += 1) {
        free(history->frames[index].data);
        history->frames[index].data = NULL;
    }
    history->size = 0;
}
