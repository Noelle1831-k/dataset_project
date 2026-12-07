#include "common.h"

ErrorCode dom_canvas(const char *canvas_id, int width, int height, int background, Canvas *out) {
    if (width < 1 || height < 1 || width > MAX_SIDE || height > MAX_SIDE) {
        return EC_RANGE;
    }
    if (background < 0 || background > MAX_COLOR) {
        return EC_RANGE;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->canvas_id, ID_CAP, "%s", canvas_id);
    out->width = width;
    out->height = height;
    out->background = background;
    return EC_NONE;
}

bool dom_fits(const Canvas *canvas, int x, int y, int w, int h) {
    return x >= 0 && y >= 0 && w >= 1 && h >= 1 &&
           x + w <= canvas->width && y + h <= canvas->height;
}

ErrorCode dom_placement(const Canvas *canvas, const char *image_id, int x, int y,
                        int w, int h, Placement *out) {
    if (!dom_fits(canvas, x, y, w, h)) {
        return EC_RANGE;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->image_id, ID_CAP, "%s", image_id);
    out->x = x;
    out->y = y;
    out->w = w;
    out->h = h;
    out->rotation = 0;
    out->border = 0;
    return EC_NONE;
}

ErrorCode dom_rotation(int value) {
    if (value != 0 && value != 90 && value != 180 && value != 270) {
        return EC_ARG;
    }
    return EC_NONE;
}
