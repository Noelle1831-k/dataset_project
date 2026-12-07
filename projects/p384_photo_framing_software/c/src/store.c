#include "app.h"

void store_init(Store *st) {
    st->frames = NULL;
    st->history = NULL;
    st->cap = 0;
    st->count = 0;
    st->hist_cap = 0;
    st->hist_len = 0;
    reset_canvas(st, 0, 0, "");
}

void reset_canvas(Store *st, int width, int height, const char *bg) {
    st->canvas_w = width;
    st->canvas_h = height;
    st->has_canvas = width > 0 && height > 0;
    strncpy(st->bg, bg, BG_LEN - 1);
    st->bg[BG_LEN - 1] = '\0';
    st->next_id = 1;
    st->count = 0;
    st->hist_len = 0;
}

void store_free(Store *st) {
    free(st->frames);
    free(st->history);
    st->frames = NULL;
    st->history = NULL;
    st->cap = 0;
    st->hist_cap = 0;
}

int index_of(const Store *st, int fid) {
    int i = 0;
    while (i < st->count) {
        if (st->frames[i].id == fid) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Frame *find_frame(Store *st, int fid) {
    int idx = index_of(st, fid);
    if (idx < 0) {
        return NULL;
    }
    return &st->frames[idx];
}

int fits(const Store *st, int x, int y, int w, int h) {
    if (x < 0 || y < 0) {
        return 0;
    }
    if (x + w > st->canvas_w) {
        return 0;
    }
    if (y + h > st->canvas_h) {
        return 0;
    }
    return 1;
}

static int grow_frames(Store *st) {
    if (st->count < st->cap) {
        return 1;
    }
    int next = st->cap == 0 ? 8 : st->cap * 2;
    Frame *block = (Frame *)realloc(st->frames, sizeof(Frame) * (size_t)next);
    if (block == NULL) {
        return 0;
    }
    st->frames = block;
    st->cap = next;
    return 1;
}

Frame *insert_frame(Store *st, const char *style, int x, int y, int w, int h,
                    int border, const char *effect) {
    if (!grow_frames(st)) {
        return NULL;
    }
    Frame *frame = &st->frames[st->count];
    frame->id = st->next_id;
    strncpy(frame->style, style, STYLE_LEN - 1);
    frame->style[STYLE_LEN - 1] = '\0';
    frame->x = x;
    frame->y = y;
    frame->w = w;
    frame->h = h;
    frame->border = border;
    strncpy(frame->effect, effect, EFFECT_LEN - 1);
    frame->effect[EFFECT_LEN - 1] = '\0';
    st->next_id += 1;
    st->count += 1;
    return frame;
}

Frame remove_at(Store *st, int idx) {
    Frame frame = st->frames[idx];
    int i = idx;
    while (i + 1 < st->count) {
        st->frames[i] = st->frames[i + 1];
        i += 1;
    }
    st->count -= 1;
    return frame;
}

int capacity(const Store *st) {
    return st->canvas_w * st->canvas_h;
}

void push_history(Store *st, const char *kind, int fid, const Snapshot *before,
                  const Frame *removed, int index) {
    if (st->hist_len >= st->hist_cap) {
        int next = st->hist_cap == 0 ? 8 : st->hist_cap * 2;
        HistoryEntry *block = (HistoryEntry *)realloc(st->history,
                                                     sizeof(HistoryEntry) * (size_t)next);
        if (block == NULL) {
            return;
        }
        st->history = block;
        st->hist_cap = next;
    }
    HistoryEntry *entry = &st->history[st->hist_len];
    strncpy(entry->kind, kind, 7);
    entry->kind[7] = '\0';
    entry->id = fid;
    entry->index = index;
    if (before != NULL) {
        entry->before = *before;
        entry->before.valid = 1;
    } else {
        memset(&entry->before, 0, sizeof(Snapshot));
    }
    if (removed != NULL) {
        entry->removed = *removed;
    } else {
        memset(&entry->removed, 0, sizeof(Frame));
    }
    st->hist_len += 1;
}

int frame_area(const Frame *frame) {
    return frame->w * frame->h;
}

void frame_line(const Frame *frame, char *out, int cap) {
    snprintf(out, (size_t)cap, "%d %s %d %d %d %d %d %s",
             frame->id, frame->style, frame->x, frame->y,
             frame->w, frame->h, frame->border, frame->effect);
}

void frame_snapshot(const Frame *frame, Snapshot *snap) {
    snap->valid = 1;
    strncpy(snap->style, frame->style, STYLE_LEN - 1);
    snap->style[STYLE_LEN - 1] = '\0';
    snap->x = frame->x;
    snap->y = frame->y;
    snap->w = frame->w;
    snap->h = frame->h;
    snap->border = frame->border;
    strncpy(snap->effect, frame->effect, EFFECT_LEN - 1);
    snap->effect[EFFECT_LEN - 1] = '\0';
}

void frame_restore(Frame *frame, const Snapshot *snap) {
    strncpy(frame->style, snap->style, STYLE_LEN - 1);
    frame->style[STYLE_LEN - 1] = '\0';
    frame->x = snap->x;
    frame->y = snap->y;
    frame->w = snap->w;
    frame->h = snap->h;
    frame->border = snap->border;
    strncpy(frame->effect, snap->effect, EFFECT_LEN - 1);
    frame->effect[EFFECT_LEN - 1] = '\0';
}
