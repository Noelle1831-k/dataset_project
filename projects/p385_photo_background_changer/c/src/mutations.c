#include "app.h"

int neighbour_total(const Canvas *canvas, int x, int y) {
    int total = get_pixel(canvas, x, y);
    total += get_pixel(canvas, x - 1, y);
    total += get_pixel(canvas, x + 1, y);
    total += get_pixel(canvas, x, y - 1);
    total += get_pixel(canvas, x, y + 1);
    return total;
}

int morph_once(Canvas *canvas, int grow) {
    unsigned char fresh[MAX_PIXELS];
    memset(fresh, 0, sizeof(fresh));
    int subject = 0;
    for (int y = 0; y < canvas->h; y += 1) {
        for (int x = 0; x < canvas->w; x += 1) {
            int keep = 0;
            int seen = neighbour_total(canvas, x, y);
            if (grow) {
                keep = seen >= 1 ? 1 : 0;
            } else {
                keep = seen == 5 ? 1 : 0;
            }
            if (keep != 0) {
                fresh[y * canvas->w + x] = 1;
                subject += 1;
            }
        }
    }
    memcpy(canvas->mask, fresh, sizeof(fresh));
    canvas->subject = subject;
    return subject;
}

const char *cmd_subject(State *st, const char *cid, int x, int y, int rw, int rh) {
    Canvas *canvas = find_canvas(st, cid);
    if (canvas == NULL) {
        return "NOT_FOUND";
    }
    int right = x + rw;
    int bottom = y + rh;
    if (right > canvas->w || bottom > canvas->h) {
        return "RANGE";
    }
    record_history(st, cid);
    int row = y;
    while (row < bottom) {
        int col = x;
        while (col < right) {
            put_pixel(canvas, col, row, 1);
            col += 1;
        }
        row += 1;
    }
    canvas->version += 1;
    return NULL;
}

const char *cmd_refine(State *st, const char *cid, const char *mode, int steps) {
    Canvas *canvas = find_canvas(st, cid);
    if (canvas == NULL) {
        return "NOT_FOUND";
    }
    if (canvas->subject == 0) {
        return "NO_SUBJECT";
    }
    record_history(st, cid);
    int grow = strcmp(mode, "grow") == 0;
    int done = 0;
    while (done < steps) {
        morph_once(canvas, grow);
        if (canvas->subject == 0) {
            break;
        }
        if (is_full(canvas)) {
            break;
        }
        done += 1;
    }
    canvas->version += 1;
    return NULL;
}

const char *cmd_apply(State *st, const char *cid, const char *color) {
    Canvas *canvas = find_canvas(st, cid);
    if (canvas == NULL) {
        return "NOT_FOUND";
    }
    if (canvas->subject == 0) {
        return "NO_SUBJECT";
    }
    record_history(st, cid);
    copy_token(canvas->newbg, color, 9);
    canvas->applied = 1;
    canvas->version += 1;
    return NULL;
}

const char *cmd_drop(State *st, const char *cid) {
    if (find_canvas(st, cid) == NULL) {
        return "NOT_FOUND";
    }
    record_history(st, cid);
    drop_canvas(st, cid);
    return NULL;
}
