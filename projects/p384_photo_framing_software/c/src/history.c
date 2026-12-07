#include "app.h"

int cmd_undo(Store *st, char *out) {
    if (st->hist_len == 0) {
        strcpy(out, "ERR NO_UNDO");
        return 0;
    }
    st->hist_len -= 1;
    HistoryEntry entry = st->history[st->hist_len];
    int fid = entry.id;
    if (strcmp(entry.kind, "frame") == 0) {
        int idx = index_of(st, fid);
        if (idx >= 0) {
            remove_at(st, idx);
        }
    } else if (strcmp(entry.kind, "delete") == 0) {
        int at = entry.index;
        if (at > st->count) {
            at = st->count;
        }
        if (at < 0) {
            at = 0;
        }
        int i = st->count;
        while (i > at) {
            st->frames[i] = st->frames[i - 1];
            i -= 1;
        }
        st->frames[at] = entry.removed;
        st->count += 1;
    } else {
        Frame *frame = find_frame(st, fid);
        if (frame != NULL && entry.before.valid) {
            frame_restore(frame, &entry.before);
        }
    }
    snprintf(out, 160, "OK UNDO %s %d", entry.kind, fid);
    return 1;
}
