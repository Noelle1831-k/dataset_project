#include "app.h"

void snapshot_push(World *w) {
    Snapshot *snap = NULL;
    if (w->snap_count >= SNAP_LIMIT) {
        int i = 0;
        for (i = 0; i + 1 < w->snap_count; ++i) {
            w->snaps[i] = w->snaps[i + 1];
        }
        w->snap_count -= 1;
    }
    snap = &w->snaps[w->snap_count];
    snap->tick = w->tick;
    snap->escaped = w->escaped;
    snap->count = w->count;
    memcpy(snap->threat, w->threat, sizeof(snap->threat));
    memcpy(snap->rows, w->survivors, sizeof(Survivor) * (size_t)w->count);
    w->snap_count += 1;
}

void snapshot_discard(World *w) {
    if (w->snap_count > 0) {
        w->snap_count -= 1;
    }
}

int cmd_undo(World *w, char **tok, int n, Buffer *out, const char **err) {
    Snapshot *snap = NULL;
    if (!require_tokens(n, 1, err)) {
        return 0;
    }
    if (w->snap_count <= 0) {
        *err = "NOUNDO";
        return 0;
    }
    w->snap_count -= 1;
    snap = &w->snaps[w->snap_count];
    w->tick = snap->tick;
    w->escaped = snap->escaped;
    w->count = snap->count;
    memcpy(w->threat, snap->threat, sizeof(w->threat));
    memcpy(w->survivors, snap->rows, sizeof(Survivor) * (size_t)snap->count);
    buffer_add(out, "UNDO ");
    buffer_add_int(out, w->tick);
    buffer_add(out, " ");
    buffer_add_int(out, w->snap_count);
    (void)tok;
    return 1;
}
