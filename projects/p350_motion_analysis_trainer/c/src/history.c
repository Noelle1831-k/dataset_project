#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push_delete(History *history, int id) {
    UndoOp op;
    op.kind = 1;
    op.id = id;
    op.score = 0;
    op.frames = 0;
    op.athlete[0] = '\0';
    op.sport[0] = '\0';
    history_push(history, &op);
}

void history_push_update(History *history, int id, int score, int frames) {
    UndoOp op;
    op.kind = 2;
    op.id = id;
    op.score = score;
    op.frames = frames;
    op.athlete[0] = '\0';
    op.sport[0] = '\0';
    history_push(history, &op);
}

void history_push_add(History *history, const Record *rec) {
    UndoOp op;
    op.kind = 3;
    op.id = rec->id;
    op.score = rec->score;
    op.frames = rec->frames;
    snprintf(op.athlete, sizeof(op.athlete), "%s", rec->athlete);
    snprintf(op.sport, sizeof(op.sport), "%s", rec->sport);
    history_push(history, &op);
}

void history_push(History *history, const UndoOp *op) {
    if (history->count >= HISTORY_CAP) {
        int i;
        for (i = 0; i + 1 < history->count; i += 1) {
            history->ops[i] = history->ops[i + 1];
        }
        history->count -= 1;
    }
    history->ops[history->count] = *op;
    history->count += 1;
}

void history_undo(History *history, Store *store, char *out, size_t cap) {
    if (history->count == 0) {
        buf_add(out, cap, "ERR EMPTY_HISTORY");
        return;
    }
    history->count -= 1;
    UndoOp op = history->ops[history->count];
    if (op.kind == 1) {
        store_remove(store, op.id);
    } else if (op.kind == 2) {
        Record *rec = store_get(store, op.id);
        if (rec != NULL) {
            rec->score = op.score;
            rec->frames = op.frames;
        }
    } else {
        Record rec;
        rec.id = op.id;
        rec.score = op.score;
        rec.frames = op.frames;
        snprintf(rec.athlete, sizeof(rec.athlete), "%s", op.athlete);
        snprintf(rec.sport, sizeof(rec.sport), "%s", op.sport);
        store_insert(store, &rec);
    }
    buf_add(out, cap, "OK UNDO %d", op.id);
}
