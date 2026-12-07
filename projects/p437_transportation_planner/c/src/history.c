#include "app.h"

void history_push(History *history, const Record *record) {
    if (history->count >= HISTORY_CAP) {
        memmove(&history->items[0], &history->items[1],
                sizeof(Record) * (HISTORY_CAP - 1));
        history->count = HISTORY_CAP - 1;
    }
    history->items[history->count] = *record;
    history->count += 1;
}

int history_pop(History *history, Record *out) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->items[history->count];
    return 1;
}

int history_size(const History *history) {
    return history->count;
}

void history_describe(const History *history, char *out, int cap) {
    int used = 0;
    int offset = 0;
    if (history->count == 0) {
        snprintf(out, (size_t)cap, "OK HIST 0 -");
        return;
    }
    used = snprintf(out, (size_t)cap, "OK HIST %d ", history->count);
    while (offset < history->count && used < cap) {
        int index = history->count - 1 - offset;
        if (offset > 0) {
            used += snprintf(out + used, (size_t)(cap - used), ",");
        }
        if (used >= cap) {
            break;
        }
        used += snprintf(out + used, (size_t)(cap - used), "%s:%s",
                         history->items[index].kind, history->items[index].rid);
        offset += 1;
    }
}

void replay(Store *state, const Record *record, char *out, int cap) {
    if (strcmp(record->kind, "ADD") == 0) {
        store_drop(state, record->rid);
        snprintf(out, (size_t)cap, "OK UNDO ADD %s", record->rid);
        return;
    }
    if (strcmp(record->kind, "UPD") == 0) {
        Route *route = store_get(state, record->rid);
        if (route == NULL) {
            snprintf(out, (size_t)cap, "ERR NOENT");
            return;
        }
        route->dist = record->prev_dist;
        route->dur = record->prev_dur;
        route->cost = record->prev_cost;
        snprintf(out, (size_t)cap, "OK UNDO UPD %s", record->rid);
        return;
    }
    if (strcmp(record->kind, "DEL") == 0) {
        if (!record->has_route) {
            snprintf(out, (size_t)cap, "ERR NOENT");
            return;
        }
        store_put(state, &record->saved);
        snprintf(out, (size_t)cap, "OK UNDO DEL %s", record->rid);
        return;
    }
    snprintf(out, (size_t)cap, "ERR CMD");
}

void undo(Store *state, char *out, int cap) {
    Record record;
    if (!history_pop(&state->history, &record)) {
        snprintf(out, (size_t)cap, "ERR EMPTY");
        return;
    }
    replay(state, &record, out, cap);
}
