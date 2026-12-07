#include "app.h"

/* Bounded state snapshot stack backing the UNDO command. */

static State history_snapshot(const Garage *garage) {
    State row;
    row = garage->state;
    return row;
}

static void history_trim(Garage *garage) {
    int keep = MAX_SNAPSHOTS;
    if (garage->history.depth <= keep) {
        return;
    }
    for (int i = keep; i < garage->history.depth; i += 1) {
        garage->history.stack[i - keep] = garage->history.stack[i];
    }
    garage->history.depth = keep;
}

void history_push(Garage *garage) {
    if (garage->history.depth >= MAX_SNAPSHOTS) {
        for (int i = 1; i < garage->history.depth; i += 1) {
            garage->history.stack[i - 1] = garage->history.stack[i];
        }
        garage->history.depth -= 1;
    }
    garage->history.stack[garage->history.depth] = history_snapshot(garage);
    garage->history.depth += 1;
    history_trim(garage);
}

void history_undo(Garage *garage, Buffer *out) {
    if (garage->history.depth == 0) {
        buf_add(out, "ERR EMPTY_HISTORY");
        return;
    }
    garage->history.depth -= 1;
    garage->state = garage->history.stack[garage->history.depth];
    buf_add(out, "OK UNDO");
}
