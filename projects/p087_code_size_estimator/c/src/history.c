#include "app.h"

History *history_create(void) {
    History *history = (History *)calloc(1, sizeof(History));
    if (history == NULL) {
        return NULL;
    }
    history->len = 0;
    history->pos = 0;
    history->batch_active = false;
    history->batch_ops = 0;
    copy_text(history->last, sizeof(history->last), "NONE");
    return history;
}

void history_free(History *history) {
    free(history);
}

void history_record(History *history, const char *label,
                    const Snapshot *before, const Snapshot *after) {
    history->len = history->pos;
    if (history->len == MAX_HISTORY) {
        memmove(&history->frames[0], &history->frames[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Frame));
        history->len -= 1;
        history->pos -= 1;
    }
    copy_text(history->frames[history->len].label,
              sizeof(history->frames[history->len].label), label);
    history->frames[history->len].before = *before;
    history->frames[history->len].after = *after;
    history->len += 1;
    history->pos = history->len;
    copy_text(history->last, sizeof(history->last), label);
}

bool history_begin(History *history, const Store *store) {
    if (history->batch_active) {
        return false;
    }
    store_snapshot(store, &history->batch_before);
    history->batch_active = true;
    history->batch_ops = 0;
    return true;
}

void history_note_batch(History *history) {
    if (history->batch_active) {
        history->batch_ops += 1;
    }
}

int history_commit(History *history, const Store *store) {
    Snapshot after;
    Snapshot before;
    int count = 0;
    if (!history->batch_active) {
        return -1;
    }
    before = history->batch_before;
    count = history->batch_ops;
    history->batch_active = false;
    history->batch_ops = 0;
    store_snapshot(store, &after);
    history_record(history, "BATCH", &before, &after);
    return count;
}

int history_rollback(History *history, Store *store) {
    int count = 0;
    if (!history->batch_active) {
        return -1;
    }
    count = history->batch_ops;
    store_restore(store, &history->batch_before);
    history->batch_active = false;
    history->batch_ops = 0;
    return count;
}

int history_undo(History *history, Store *store, int count) {
    int done = 0;
    while (count > 0 && history->pos > 0) {
        history->pos -= 1;
        store_restore(store, &history->frames[history->pos].before);
        done += 1;
        count -= 1;
    }
    return done;
}

int history_redo(History *history, Store *store, int count) {
    int done = 0;
    while (count > 0 && history->pos < history->len) {
        store_restore(store, &history->frames[history->pos].after);
        history->pos += 1;
        done += 1;
        count -= 1;
    }
    return done;
}
