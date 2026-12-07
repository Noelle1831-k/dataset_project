#include "app.h"

void canvas_reset(Canvas *canvas) {
    if (canvas->cells != NULL) {
        free(canvas->cells);
    }
    canvas->cells = NULL;
    canvas->w = 0;
    canvas->h = 0;
}

void canvas_init(Canvas *canvas, int width, int height, int fill) {
    int total = width * height;
    int i = 0;
    canvas_reset(canvas);
    canvas->cells = (int *)malloc(sizeof(int) * (size_t)total);
    if (canvas->cells == NULL) {
        return;
    }
    canvas->w = width;
    canvas->h = height;
    while (i < total) {
        canvas->cells[i] = fill;
        i += 1;
    }
}

int canvas_index(const Canvas *canvas, int x, int y) {
    return y * canvas->w + x;
}

int canvas_get(const Canvas *canvas, int x, int y) {
    return canvas->cells[canvas_index(canvas, x, y)];
}

void canvas_put(Canvas *canvas, int x, int y, int value) {
    canvas->cells[canvas_index(canvas, x, y)] = value;
}

int canvas_inside(const Canvas *canvas, int x, int y) {
    if (x < 0 || y < 0) {
        return 0;
    }
    if (x >= canvas->w || y >= canvas->h) {
        return 0;
    }
    return 1;
}

int canvas_area(const Canvas *canvas) {
    return canvas->w * canvas->h;
}

int canvas_build(Canvas *canvas, int width, int height, int fill) {
    if (!app_capacity_ok(width, height)) {
        return 0;
    }
    canvas_init(canvas, width, height, fill);
    return canvas->cells != NULL;
}

void canvas_move(Canvas *dst, Canvas *src) {
    canvas_reset(dst);
    dst->w = src->w;
    dst->h = src->h;
    dst->cells = src->cells;
    src->w = 0;
    src->h = 0;
    src->cells = NULL;
}

void engine_reset(Engine *engine) {
    canvas_reset(&engine->canvas);
    engine->live = 0;
}

int row_counts(const Canvas *canvas, int *rows, int cap) {
    int n = 0;
    int y = 0;
    while (y < canvas->h && n < cap) {
        int total = 0;
        int base = y * canvas->w;
        int x = 0;
        while (x < canvas->w) {
            if (canvas->cells[base + x] == 1) {
                total += 1;
            }
            x += 1;
        }
        rows[n] = total;
        n += 1;
        y += 1;
    }
    return n;
}

int count_value(const Canvas *canvas, int value) {
    int total = 0;
    int i = 0;
    int size = canvas->w * canvas->h;
    while (i < size) {
        if (canvas->cells[i] == value) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

void dims_text(const Canvas *canvas, char *out, size_t cap) {
    snprintf(out, cap, "%d %d", canvas->w, canvas->h);
}

void snapshot_empty(Snapshot *snap) {
    snap->has_canvas = 0;
    snap->w = 0;
    snap->h = 0;
    snap->cells = NULL;
}

void snapshot_from_canvas(Snapshot *snap, const Canvas *canvas) {
    int size = canvas->w * canvas->h;
    snap->has_canvas = 1;
    snap->w = canvas->w;
    snap->h = canvas->h;
    snap->cells = (int *)malloc(sizeof(int) * (size_t)size);
    if (snap->cells == NULL) {
        snap->has_canvas = 0;
        snap->w = 0;
        snap->h = 0;
        return;
    }
    memcpy(snap->cells, canvas->cells, sizeof(int) * (size_t)size);
}

void snapshot_free(Snapshot *snap) {
    if (snap->cells != NULL) {
        free(snap->cells);
    }
    snap->cells = NULL;
    snap->has_canvas = 0;
}

void engine_load(Engine *engine, const Snapshot *snap) {
    int size = snap->w * snap->h;
    canvas_reset(&engine->canvas);
    if (!snap->has_canvas || snap->cells == NULL) {
        engine->live = 0;
        return;
    }
    engine->canvas.cells = (int *)malloc(sizeof(int) * (size_t)size);
    if (engine->canvas.cells == NULL) {
        engine->live = 0;
        return;
    }
    engine->canvas.w = snap->w;
    engine->canvas.h = snap->h;
    memcpy(engine->canvas.cells, snap->cells, sizeof(int) * (size_t)size);
    engine->live = 1;
}
