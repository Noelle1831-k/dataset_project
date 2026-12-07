#include "app.h"

void record_history(State *st, const char *cid) {
    const Canvas *canvas = find_canvas_const(st, cid);
    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.existed = canvas == NULL ? 0 : 1;
    copy_token(entry.id, cid, 16);
    if (canvas != NULL) {
        entry.snap = *canvas;
    }
    if (st->hist_count >= HISTORY_LIMIT) {
        for (int i = 0; i + 1 < st->hist_count; i += 1) {
            st->history[i] = st->history[i + 1];
        }
        st->hist_count -= 1;
    }
    st->history[st->hist_count] = entry;
    st->hist_count += 1;
}

int history_depth(const State *st) {
    return st->hist_count;
}

const char *undo_history(State *st, char *cid_out) {
    if (st->hist_count == 0) {
        return "EMPTY_HISTORY";
    }
    HistoryEntry entry = st->history[st->hist_count - 1];
    st->hist_count -= 1;
    copy_token(cid_out, entry.id, 16);
    if (!entry.existed) {
        drop_canvas(st, entry.id);
        return NULL;
    }
    Canvas *canvas = find_canvas(st, entry.id);
    if (canvas == NULL) {
        if (st->count >= MAX_CANVASES) {
            return "LIMIT";
        }
        canvas = &st->canvases[st->count];
        st->count += 1;
    }
    *canvas = entry.snap;
    return NULL;
}
