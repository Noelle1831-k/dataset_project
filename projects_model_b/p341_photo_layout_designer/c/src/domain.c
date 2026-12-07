#include "common.h"

Frame dom_frame(const char *photo, int x, int y, int w, int h, int border, int zorder) {
    Frame frame;
    memset(&frame, 0, sizeof(frame));
    snprintf(frame.photo, sizeof(frame.photo), "%s", photo);
    frame.x = x;
    frame.y = y;
    frame.w = w;
    frame.h = h;
    frame.border = border;
    frame.zorder = zorder;
    return frame;
}

void dom_layout_init(Layout *layout, const char *ident, int width, int height) {
    memset(layout, 0, sizeof(*layout));
    snprintf(layout->ident, sizeof(layout->ident), "%s", ident);
    layout->width = width;
    layout->height = height;
    layout->frames.count = 0;
}

int64_t dom_area(const Frame *frame) {
    return (int64_t)frame->w * (int64_t)frame->h;
}

int64_t dom_ring_px(const Frame *frame) {
    return (int64_t)frame->border * 2 * (int64_t)(frame->w + frame->h);
}

void dom_center(const Frame *frame, int *cx, int *cy) {
    *cx = frame->x + frame->w / 2;
    *cy = frame->y + frame->h / 2;
}

int dom_fits(const Layout *layout, int x, int y, int w, int h) {
    if (x < 0 || y < 0) {
        return 0;
    }
    if (x + w > layout->width) {
        return 0;
    }
    return y + h <= layout->height;
}

int dom_zorder_used(const Layout *layout, int zorder, const char *skip) {
    for (int i = 0; i < layout->frames.count; ++i) {
        const Frame *frame = &layout->frames.items[i];
        if (skip != NULL && strcmp(frame->photo, skip) == 0) {
            continue;
        }
        if (frame->zorder == zorder) {
            return 1;
        }
    }
    return 0;
}

int dom_first_free_zorder(const Layout *layout) {
    for (int slot = 0; slot <= 99; ++slot) {
        if (!dom_zorder_used(layout, slot, NULL)) {
            return slot;
        }
    }
    return -1;
}

void dom_snapshot(const Layout *layout, FrameTable *out) {
    out->count = layout->frames.count;
    memcpy(out->items, layout->frames.items, sizeof(Frame) * (size_t)layout->frames.count);
}
