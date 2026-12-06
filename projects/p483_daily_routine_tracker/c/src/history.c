#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

int history_record(History *history, Store *store, const char *label) {
    if (history->count >= MAX_HISTORY) {
        free(history->frames[0].snap);
        for (int i = 0; i + 1 < history->count; i += 1) {
            history->frames[i] = history->frames[i + 1];
        }
        history->count -= 1;
    }
    Snapshot *snap = (Snapshot *)malloc(sizeof(Snapshot));
    if (snap == NULL) {
        return 0;
    }
    store_snapshot(store, snap);
    snprintf(history->frames[history->count].label,
             sizeof(history->frames[history->count].label), "%s", label);
    history->frames[history->count].snap = snap;
    history->count += 1;
    return 1;
}

int history_undo(History *history, Store *store, char *label, int cap) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    Frame *frame = &history->frames[history->count];
    store_restore(store, frame->snap);
    snprintf(label, (size_t)cap, "%s", frame->label);
    free(frame->snap);
    frame->snap = NULL;
    return 1;
}
