#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push(History *history, const HistoryRecord *record) {
    if (history->count == MAX_HISTORY) {
        for (int i = 0; i + 1 < history->count; ++i) {
            history->items[i] = history->items[i + 1];
        }
        history->count -= 1;
    }
    history->items[history->count] = *record;
    history->count += 1;
}

int history_pop(History *history, HistoryRecord *out) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->items[history->count];
    return 1;
}

static void undo_add(Store *store, const HistoryRecord *record, char *out, size_t cap) {
    store_drop(store, record->sid);
    snprintf(out, cap, "OK UNDO %s", record->sid);
}

static void undo_del(Store *store, const HistoryRecord *record, char *out, size_t cap) {
    store_put(store, &record->session);
    snprintf(out, cap, "OK UNDO %s", record->sid);
}

void history_undo(Store *store, History *history, char *out, size_t cap) {
    HistoryRecord record;
    if (!history_pop(history, &record)) {
        set_text(out, cap, "ERR NO_UNDO");
        return;
    }
    if (record.op == 0) {
        undo_add(store, &record, out, cap);
        return;
    }
    if (record.op == 3) {
        undo_del(store, &record, out, cap);
        return;
    }
    Session *session = store_get(store, record.sid);
    if (session == NULL) {
        set_text(out, cap, "ERR NOTFOUND");
        return;
    }
    if (record.op == 1) {
        session->logged -= record.delta;
        if (session->logged < 0) {
            session->logged = 0;
        }
    } else {
        session->minutes = record.minutes;
        session->priority = record.priority;
    }
    snprintf(out, cap, "OK UNDO %s", record.sid);
}
