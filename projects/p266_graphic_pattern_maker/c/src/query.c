#include "app.h"

void source_point(int tx, int ty, int sw, int sh, int rot, int *sx, int *sy) {
    if (rot == 0) {
        *sx = tx;
        *sy = ty;
        return;
    }
    if (rot == 90) {
        *sx = ty;
        *sy = sh - 1 - tx;
        return;
    }
    if (rot == 180) {
        *sx = sw - 1 - tx;
        *sy = sh - 1 - ty;
        return;
    }
    *sx = sw - 1 - ty;
    *sy = tx;
}

void pattern_extent(const Pattern *pattern, int scale, int rot, int *bw, int *bh) {
    int sw = pattern->width * scale;
    int sh = pattern->height * scale;
    if (rot == 90 || rot == 270) {
        *bw = sh;
        *bh = sw;
        return;
    }
    *bw = sw;
    *bh = sh;
}

int sample_transformed(const Pattern *pattern, int tx, int ty, int scale, int rot) {
    int sw = pattern->width * scale;
    int sh = pattern->height * scale;
    int sx = 0;
    int sy = 0;
    source_point(tx, ty, sw, sh, rot, &sx, &sy);
    if (sx < 0 || sy < 0 || sx >= sw || sy >= sh) {
        return 0;
    }
    int px = sx / scale;
    int py = sy / scale;
    return pattern_cell(pattern, px, py);
}

int pixel_value(const Canvas *canvas, long long x, long long y, int *value) {
    if (canvas == NULL) {
        return 0;
    }
    if (!inside_ll(canvas, x, y)) {
        return 0;
    }
    *value = canvas_get(canvas, (int)x, (int)y);
    return 1;
}
