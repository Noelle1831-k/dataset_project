#include "common.h"

static StatusCode checked_int(const Fields *fields, const char *key, i64 low, i64 high, i64 *out) {
    const char *value = fld_get(fields, key);
    i64 number;
    if (value == NULL) {
        return ST_BAD_ARG;
    }
    if (lex_parse_int(value, &number) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (number < low || number > high) {
        return ST_BAD_ARG;
    }
    *out = number;
    return ST_OK;
}

i64 dom_area(const Element *element) {
    return element->w * element->h;
}

i64 dom_right(const Element *element) {
    return element->x + element->w;
}

i64 dom_bottom(const Element *element) {
    return element->y + element->h;
}

StatusCode dom_build(const Fields *fields, Element *out) {
    static const char *const required[] = {"id", "kind", "x", "y", "w", "h", "layer"};
    StatusCode status;
    status = lex_check_keys(fields, required, 7, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(*out));
    if (lex_parse_id(fld_get(fields, "id"), out->eid) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_parse_kind(fld_get(fields, "kind"), out->kind) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (checked_int(fields, "x", 0, 9999, &out->x) != ST_OK ||
        checked_int(fields, "y", 0, 9999, &out->y) != ST_OK ||
        checked_int(fields, "w", 1, 9999, &out->w) != ST_OK ||
        checked_int(fields, "h", 1, 9999, &out->h) != ST_OK ||
        checked_int(fields, "layer", 0, 99, &out->layer) != ST_OK) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_update(const Element *element, const Fields *fields, Element *out) {
    static const char *const optional[] = {"kind", "x", "y", "w", "h", "layer"};
    static const char *const required[] = {"id"};
    StatusCode status;
    *out = *element;
    status = lex_check_keys(fields, required, 1, optional, 6);
    if (status != ST_OK) {
        return status;
    }
    if (fields->count <= 1) {
        return ST_BAD_ARG;
    }
    if (fld_has(fields, "kind") && lex_parse_kind(fld_get(fields, "kind"), out->kind) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (fld_has(fields, "x") && checked_int(fields, "x", 0, 9999, &out->x) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (fld_has(fields, "y") && checked_int(fields, "y", 0, 9999, &out->y) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (fld_has(fields, "w") && checked_int(fields, "w", 1, 9999, &out->w) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (fld_has(fields, "h") && checked_int(fields, "h", 1, 9999, &out->h) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (fld_has(fields, "layer") && checked_int(fields, "layer", 0, 99, &out->layer) != ST_OK) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

i64 dom_overlap(const Element *left, const Element *right_item) {
    i64 right_edge = dom_right(left) < dom_right(right_item) ? dom_right(left) : dom_right(right_item);
    i64 bottom_edge = dom_bottom(left) < dom_bottom(right_item) ? dom_bottom(left) : dom_bottom(right_item);
    i64 left_edge = left->x > right_item->x ? left->x : right_item->x;
    i64 top_edge = left->y > right_item->y ? left->y : right_item->y;
    i64 width = right_edge - left_edge;
    i64 height = bottom_edge - top_edge;
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return width * height;
}

void dom_row(const Element *element, char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "ROW id=%s kind=%s x=%" PRId64 " y=%" PRId64 " w=%" PRId64
             " h=%" PRId64 " layer=%" PRId64 " area=%" PRId64,
             element->eid, element->kind, element->x, element->y,
             element->w, element->h, element->layer, dom_area(element));
}
