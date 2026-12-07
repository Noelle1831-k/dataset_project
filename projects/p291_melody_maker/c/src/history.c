#include "app.h"

void history_record(History *hist, const Op *op)
{
    if (hist->count >= MAX_HIST) {
        int i;
        for (i = 1; i < MAX_HIST; i += 1) {
            hist->ops[i - 1] = hist->ops[i];
        }
        hist->count = MAX_HIST - 1;
    }
    hist->ops[hist->count] = *op;
    hist->count += 1;
}

static void undo_add_like(Store *st, const Op *op, char *out, int cap, const char *label)
{
    int idx = store_find(st, op->sid);
    if (idx >= 0) {
        store_remove(st, idx);
    }
    sb_add(out, cap, 0, "OK UNDO %s %s", label, op->sid);
}

static void undo_set(Store *st, const Op *op, char *out, int cap)
{
    int idx = store_find(st, op->sid);
    if (idx >= 0) {
        if (strcmp(op->field, "pitch") == 0) {
            st->events[idx].pitch = op->old_v;
        } else if (strcmp(op->field, "dur") == 0) {
            st->events[idx].dur = op->old_v;
        } else if (strcmp(op->field, "vel") == 0) {
            st->events[idx].vel = op->old_v;
        }
    }
    sb_add(out, cap, 0, "OK UNDO SET %s", op->sid);
}

static void undo_del(Store *st, const Op *op, char *out, int cap)
{
    if (op->has_note) {
        store_insert(st, op->pos, &op->note);
    }
    sb_add(out, cap, 0, "OK UNDO DEL %s", op->sid);
}

static void undo_style(Store *st, const Op *op, char *out, int cap)
{
    if (op->style_idx >= 0 && op->style_idx < STYLE_COUNT) {
        st->style_idx = op->style_idx;
    }
    sb_add(out, cap, 0, "OK UNDO STYLE %s", style_name(st));
}

int history_undo(Store *st, History *hist, char *out, int cap)
{
    Op op;
    if (hist->count <= 0) {
        sb_add(out, cap, 0, "ERR NO_UNDO");
        return -1;
    }
    hist->count -= 1;
    op = hist->ops[hist->count];
    if (op.kind == 1) {
        undo_add_like(st, &op, out, cap, "ADD");
    } else if (op.kind == 2) {
        undo_add_like(st, &op, out, cap, "COPY");
    } else if (op.kind == 3) {
        undo_set(st, &op, out, cap);
    } else if (op.kind == 4) {
        undo_del(st, &op, out, cap);
    } else if (op.kind == 5) {
        undo_style(st, &op, out, cap);
    } else {
        sb_add(out, cap, 0, "ERR NO_UNDO");
        return -1;
    }
    return 0;
}
