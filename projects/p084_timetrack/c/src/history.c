#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, const char *entry_id, const char *prev_category,
                    int prev_minutes, int had_prev) {
    if (history->count >= MAX_HISTORY) {
        for (int index = 0; index + 1 < history->count; index += 1) {
            history->records[index] = history->records[index + 1];
        }
        history->count -= 1;
    }
    HistoryRecord *slot = &history->records[history->count];
    copy_text(slot->entry_id, entry_id, MAX_TOKEN);
    copy_text(slot->prev_category, prev_category, MAX_TOKEN);
    slot->prev_minutes = prev_minutes;
    slot->had_prev = had_prev;
    history->count += 1;
}

int history_pop(History *history, HistoryRecord *out) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->records[history->count];
    return 1;
}

const char *undo_last(Store *store, History *history, char *entry_id_out) {
    HistoryRecord payload;
    entry_id_out[0] = '\0';
    if (!history_pop(history, &payload)) {
        return "ERR EMPTY";
    }
    copy_text(entry_id_out, payload.entry_id, MAX_TOKEN);
    if (payload.had_prev) {
        if (store_count(store) >= MAX_ENTRIES && !store_contains(store, payload.entry_id)) {
            return "ERR FULL";
        }
        store_put(store, payload.entry_id, payload.prev_category, payload.prev_minutes);
        return "OK";
    }
    store_remove(store, payload.entry_id);
    return "OK";
}
