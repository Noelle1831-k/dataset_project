#include "app.h"

int blend_value(int old_value, int color, int opacity) {
    int keep = 100 - opacity;
    return (old_value * keep + color * opacity) / 100;
}

int apply_pattern(Canvas *canvas, PatternLibrary *library, History *history,
                  const char *name, long long x, long long y, long long scale,
                  long long rot, long long opacity, const char **err) {
    if (canvas == NULL) {
        *err = "NOINIT";
        return 0;
    }
    Pattern *pattern = library_find(library, name);
    if (pattern == NULL) {
        *err = "NOPATTERN";
        return 0;
    }
    if (!in_range(scale, 1, 4)) {
        *err = "VALUE";
        return 0;
    }
    if (!valid_rotation(rot)) {
        *err = "VALUE";
        return 0;
    }
    if (!in_range(opacity, 0, 100)) {
        *err = "VALUE";
        return 0;
    }
    if (!inside_ll(canvas, x, y)) {
        *err = "BOUNDS";
        return 0;
    }
    int bw = 0;
    int bh = 0;
    pattern_extent(pattern, (int)scale, (int)rot, &bw, &bh);
    history_push(history, canvas);
    int anchor_x = (int)x;
    int anchor_y = (int)y;
    int step = (int)scale;
    for (int ty = 0; ty < bh; ty += 1) {
        for (int tx = 0; tx < bw; tx += 1) {
            int color = sample_transformed(pattern, tx, ty, step, (int)rot);
            if (color == 0) {
                continue;
            }
            int gx = anchor_x + tx;
            int gy = anchor_y + ty;
            if (!canvas_inside(canvas, gx, gy)) {
                continue;
            }
            int old_value = canvas_get(canvas, gx, gy);
            canvas_put(canvas, gx, gy, blend_value(old_value, color, (int)opacity));
        }
    }
    return 1;
}

int fill_rect(Canvas *canvas, History *history, long long x0, long long y0,
              long long x1, long long y1, long long color, const char **err) {
    if (canvas == NULL) {
        *err = "NOINIT";
        return 0;
    }
    if (!valid_color(color)) {
        *err = "VALUE";
        return 0;
    }
    if (!inside_ll(canvas, x0, y0) || !inside_ll(canvas, x1, y1)) {
        *err = "BOUNDS";
        return 0;
    }
    if (x0 > x1 || y0 > y1) {
        *err = "BOUNDS";
        return 0;
    }
    history_push(history, canvas);
    int left = (int)x0;
    int top = (int)y0;
    int right = (int)x1;
    int bottom = (int)y1;
    int value = (int)color;
    for (int row = top; row <= bottom; row += 1) {
        for (int col = left; col <= right; col += 1) {
            canvas_put(canvas, col, row, value);
        }
    }
    return 1;
}
