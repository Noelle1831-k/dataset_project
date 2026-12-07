#include "common.h"

const char *const KINDS[5] = {"rect", "ellipse", "text", "icon", "image"};
const char *const STYLES[3] = {"solid", "outline", "dashed"};
const char *const LABELS[3] = {"flow", "ref", "group"};

int dom_clamp(int value, int lo, int hi) {
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

bool dom_fits(int x, int y, int w, int h) {
    if (x < 0 || y < 0 || w < 1 || h < 1) {
        return false;
    }
    if (x > CANVAS_W || y > CANVAS_H || w > CANVAS_W || h > CANVAS_H) {
        return false;
    }
    return x + w <= CANVAS_W && y + h <= CANVAS_H;
}

int dom_area(const Element *element) {
    return element->w * element->h;
}

StatusCode dom_build(const char *id, const char *kind, int x, int y, int w, int h,
                     const char *style, const char *note, Element *out) {
    Element temp;
    memset(&temp, 0, sizeof(temp));
    StatusCode status = lex_id(id, temp.id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(kind, KINDS, 5, temp.kind, KIND_CAP);
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(style, STYLES, 3, temp.style, STYLE_CAP);
    if (status != ST_OK) {
        return status;
    }
    if (!dom_fits(x, y, w, h)) {
        return ST_BAD_ARG;
    }
    if (note[0] != '\0') {
        status = lex_note(note, temp.note);
        if (status != ST_OK) {
            return status;
        }
    }
    temp.x = x;
    temp.y = y;
    temp.w = w;
    temp.h = h;
    *out = temp;
    return ST_OK;
}

void dom_move(Element *element, int dx, int dy) {
    element->x = dom_clamp(element->x + dx, 0, CANVAS_W - element->w);
    element->y = dom_clamp(element->y + dy, 0, CANVAS_H - element->h);
}

void dom_scale(Element *element, int scale_bp) {
    const int64_t next_w = (int64_t)element->w * scale_bp / 10000;
    const int64_t next_h = (int64_t)element->h * scale_bp / 10000;
    element->w = dom_clamp((int)next_w, 1, CANVAS_W - element->x);
    element->h = dom_clamp((int)next_h, 1, CANVAS_H - element->y);
}

void dom_fields(const Element *element, char *buf, size_t cap) {
    snprintf(buf, cap, "id=%s kind=%s x=%d y=%d w=%d h=%d style=%s",
             element->id, element->kind, element->x, element->y,
             element->w, element->h, element->style);
}
