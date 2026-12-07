#include "app.h"

void make_set(InverseOp *op, const char *id, int value) {
    op->kind = 0;
    op->value = value;
    memset(op->id, 0, ID_BUF);
    memcpy(op->id, id, ID_BUF - 1);
    op->id[ID_BUF - 1] = '\0';
}

void make_del(InverseOp *op, const char *id) {
    op->kind = 1;
    op->value = 0;
    memset(op->id, 0, ID_BUF);
    memcpy(op->id, id, ID_BUF - 1);
    op->id[ID_BUF - 1] = '\0';
}

void history_init(History *history) {
    history->count = 0;
    history->limit = HISTORY_LIMIT;
}

void hist_push(History *history, const InverseOp *ops, int count) {
    if (count <= 0) {
        return;
    }
    if (count > BATCH_MAX) {
        count = BATCH_MAX;
    }
    if (history->count >= history->limit) {
        memmove(&history->frames[0], &history->frames[1],
                sizeof(HistoryFrame) * (size_t)(history->limit - 1));
        history->count = history->limit - 1;
    }
    HistoryFrame *frame = &history->frames[history->count];
    frame->count = count;
    memcpy(frame->ops, ops, sizeof(InverseOp) * (size_t)count);
    history->count += 1;
}

void hist_replay(Dataset *ds, const HistoryFrame *frame) {
    int index = frame->count - 1;
    while (index >= 0) {
        const InverseOp *op = &frame->ops[index];
        if (op->kind == 0) {
            ds_put(ds, op->id, op->value);
        } else {
            ds_remove(ds, op->id);
        }
        index -= 1;
    }
    ds_touch(ds);
}

int hist_undo(Dataset *ds, History *history) {
    if (history->count <= 0) {
        return -1;
    }
    HistoryFrame frame = history->frames[history->count - 1];
    history->count -= 1;
    hist_replay(ds, &frame);
    return frame.count;
}
