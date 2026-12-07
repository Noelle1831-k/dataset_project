#include "app.h"

void history_init(History *history) {
    history->actions = NULL;
    history->size = 0;
    history->capacity = 0;
    history->next_seq = 1;
}

void history_free(History *history) {
    free(history->actions);
    history->actions = NULL;
    history->size = 0;
    history->capacity = 0;
}

void history_record(History *history, const char *kind, const char *entity,
                    const Condition *before) {
    Action action;
    memset(&action, 0, sizeof(action));
    action.seq = history->next_seq;
    snprintf(action.kind, MAX_WORD, "%s", kind);
    snprintf(action.entity, MAX_WORD, "%s", entity);
    if (before != NULL) {
        action.has_before = 1;
        action.before = *before;
    }
    history->next_seq += 1;
    if (history->size == history->capacity) {
        size_t next = history->capacity == 0 ? 8 : history->capacity * 2;
        Action *grown = realloc(history->actions, next * sizeof(Action));
        if (grown == NULL) {
            return;
        }
        history->actions = grown;
        history->capacity = next;
    }
    history->actions[history->size] = action;
    history->size += 1;
}

int history_undo(History *history, Store *store, Action *out) {
    Action action;
    if (history->size == 0) {
        return 0;
    }
    action = history->actions[history->size - 1];
    history->size -= 1;
    if (strcmp(action.kind, "ADD") == 0) {
        store_delete(store, action.entity);
    } else if (strcmp(action.kind, "UPDATE") == 0 ||
               strcmp(action.kind, "DEL") == 0) {
        store_put(store, &action.before);
    } else if (strcmp(action.kind, "ANALYZE") == 0) {
        store_remove_case(store, action.entity);
    }
    *out = action;
    return 1;
}

int history_recent(const History *history, int limit, Action *out, int max_out) {
    int count = limit;
    int written = 0;
    int index = 0;
    if (count > (int)history->size) {
        count = (int)history->size;
    }
    if (count > max_out) {
        count = max_out;
    }
    index = (int)history->size - 1;
    while (index >= (int)history->size - count && written < max_out) {
        out[written] = history->actions[(size_t)index];
        written += 1;
        index -= 1;
    }
    return written;
}
