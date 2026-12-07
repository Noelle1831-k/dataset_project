#include "app.h"

void state_init(State *st) {
    st->count = 0;
    st->hist_count = 0;
    memset(st->canvases, 0, sizeof(st->canvases));
    memset(st->history, 0, sizeof(st->history));
}

int canvas_count(const State *st) {
    return st->count;
}

Canvas *find_canvas(State *st, const char *cid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->canvases[i].id, cid) == 0) {
            return &st->canvases[i];
        }
    }
    return NULL;
}

const Canvas *find_canvas_const(const State *st, const char *cid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->canvases[i].id, cid) == 0) {
            return &st->canvases[i];
        }
    }
    return NULL;
}

Canvas *add_canvas(State *st, const char *cid, int w, int h, const char *bg) {
    Canvas *slot = &st->canvases[st->count];
    memset(slot, 0, sizeof(Canvas));
    copy_token(slot->id, cid, 16);
    copy_token(slot->bg, bg, 9);
    slot->w = w;
    slot->h = h;
    slot->subject = 0;
    slot->applied = 0;
    slot->version = 0;
    st->count += 1;
    return slot;
}

int drop_canvas(State *st, const char *cid) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->canvases[i].id, cid) == 0) {
            for (int k = i; k + 1 < st->count; k += 1) {
                st->canvases[k] = st->canvases[k + 1];
            }
            st->count -= 1;
            memset(&st->canvases[st->count], 0, sizeof(Canvas));
            return 1;
        }
    }
    return 0;
}

int canvas_area(const Canvas *canvas) {
    return canvas->w * canvas->h;
}

int get_pixel(const Canvas *canvas, int x, int y) {
    if (x < 0 || y < 0 || x >= canvas->w || y >= canvas->h) {
        return 0;
    }
    return (int)canvas->mask[y * canvas->w + x];
}

int put_pixel(Canvas *canvas, int x, int y, int value) {
    int index = y * canvas->w + x;
    int old = (int)canvas->mask[index];
    if (old == value) {
        return 0;
    }
    canvas->mask[index] = (unsigned char)value;
    if (value != 0) {
        canvas->subject += 1;
        return 1;
    }
    canvas->subject -= 1;
    return -1;
}

int coverage_bp(const Canvas *canvas) {
    int area = canvas_area(canvas);
    if (area <= 0) {
        return 0;
    }
    return canvas->subject * 10000 / area;
}

int is_full(const Canvas *canvas) {
    return canvas->subject >= canvas_area(canvas);
}
