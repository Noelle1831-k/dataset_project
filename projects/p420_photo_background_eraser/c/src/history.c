#include "app.h"

void history_init(History *history, int limit) {
    history->limit = limit;
    history->count = 0;
    history->entries = (Snapshot *)malloc(sizeof(Snapshot) * (size_t)limit);
    if (history->entries == NULL) {
        history->limit = 0;
    }
}

void history_push(History *history, Snapshot *snap) {
    int i = 0;
    if (history->limit <= 0 || history->entries == NULL) {
        snapshot_free(snap);
        return;
    }
    if (history->count >= history->limit) {
        snapshot_free(&history->entries[0]);
        for (i = 1; i < history->count; i += 1) {
            history->entries[i - 1] = history->entries[i];
        }
        history->count -= 1;
    }
    history->entries[history->count] = *snap;
    history->count += 1;
    snap->cells = NULL;
    snap->has_canvas = 0;
}

int history_undo(History *history, Snapshot *out) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->entries[history->count];
    history->entries[history->count].cells = NULL;
    history->entries[history->count].has_canvas = 0;
    return 1;
}

void history_capture(const Engine *engine, Snapshot *snap) {
    if (!engine->live || engine->canvas.cells == NULL) {
        snapshot_empty(snap);
        return;
    }
    snapshot_from_canvas(snap, &engine->canvas);
}

int history_rollback(History *history, Engine *engine) {
    Snapshot snap;
    if (!history_undo(history, &snap)) {
        return 0;
    }
    engine_load(engine, &snap);
    snapshot_free(&snap);
    return 1;
}
