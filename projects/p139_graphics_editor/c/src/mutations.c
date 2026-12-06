#include "app.h"

static long long scale_pixels(long long pixels, long long new_area, long long old_area) {
    if (old_area <= 0 || new_area <= 0) {
        return 0;
    }
    long long value = pixels * new_area;
    if (value < 0) {
        return 0;
    }
    return value / old_area;
}

static long long floor_div(long long value, long long divisor) {
    long long q = value / divisor;
    long long r = value % divisor;
    if (r != 0 && value < 0) {
        q -= 1;
    }
    return q;
}

const char *make_layer(Store *store, const char *ident, const char *w_tok, const char *h_tok) {
    if (store_find(store, ident) != NULL) {
        return "DUP";
    }
    if (!valid_id(ident)) {
        return "BADID";
    }
    long long w = 0;
    long long h = 0;
    if (!parse_ranged(w_tok, 1, GFX_MAX_DIM, &w) || !parse_ranged(h_tok, 1, GFX_MAX_DIM, &h)) {
        return "RANGE";
    }
    Layer layer = build_layer(ident, w, h);
    if (!store_add(store, &layer)) {
        return "DUP";
    }
    return NULL;
}

const char *crop_layer(Store *store, const char *ident, const char *x_tok, const char *y_tok, const char *cw_tok, const char *ch_tok) {
    Layer *layer = store_find(store, ident);
    if (layer == NULL) {
        return "NOENT";
    }
    long long x = 0;
    long long y = 0;
    long long cw = 0;
    long long ch = 0;
    if (!parse_ranged(x_tok, 0, GFX_MAX_DIM, &x) || !parse_ranged(y_tok, 0, GFX_MAX_DIM, &y)) {
        return "RANGE";
    }
    if (!parse_ranged(cw_tok, 1, GFX_MAX_DIM, &cw) || !parse_ranged(ch_tok, 1, GFX_MAX_DIM, &ch)) {
        return "RANGE";
    }
    if (x + cw > layer->w || y + ch > layer->h) {
        return "RANGE";
    }
    long long old_area = layer->w * layer->h;
    long long old_rev = layer->rev;
    layer->pixels = scale_pixels(layer->pixels, cw * ch, old_area);
    layer->w = cw;
    layer->h = ch;
    if (old_rev > 1) {
        snprintf(layer->parent, GFX_PARENT_CAP, "%s@%lld", layer->id, old_rev);
    } else {
        strcpy(layer->parent, "-");
    }
    layer->rev = old_rev + 1;
    return NULL;
}

const char *resize_layer(Store *store, const char *ident, const char *nw_tok, const char *nh_tok) {
    Layer *layer = store_find(store, ident);
    if (layer == NULL) {
        return "NOENT";
    }
    long long nw = 0;
    long long nh = 0;
    if (!parse_ranged(nw_tok, 1, GFX_MAX_DIM, &nw) || !parse_ranged(nh_tok, 1, GFX_MAX_DIM, &nh)) {
        return "RANGE";
    }
    long long old_area = layer->w * layer->h;
    layer->pixels = scale_pixels(layer->pixels, nw * nh, old_area);
    layer->w = nw;
    layer->h = nh;
    layer->rev += 1;
    return NULL;
}

const char *rotate_layer(Store *store, const char *ident, const char *deg_tok) {
    Layer *layer = store_find(store, ident);
    if (layer == NULL) {
        return "NOENT";
    }
    long long deg = 0;
    if (!parse_int(deg_tok, &deg)) {
        return "RANGE";
    }
    if (deg != 0 && deg != 90 && deg != 180 && deg != 270) {
        return "RANGE";
    }
    if (deg == 90 || deg == 270) {
        long long old_w = layer->w;
        layer->w = layer->h;
        layer->h = old_w;
    }
    layer->angle = deg;
    layer->rev += 1;
    return NULL;
}

const char *adjust_layer(Store *store, const char *ident, const char *field, const char *delta_tok) {
    Layer *layer = store_find(store, ident);
    if (layer == NULL) {
        return "NOENT";
    }
    if (strcmp(field, "bright") != 0 && strcmp(field, "contrast") != 0) {
        return "BADARGS";
    }
    long long delta = 0;
    if (!parse_ranged(delta_tok, -GFX_MAX_ADJUST, GFX_MAX_ADJUST, &delta)) {
        return "RANGE";
    }
    if (strcmp(field, "bright") == 0) {
        long long target = layer->bright + delta;
        if (target > GFX_MAX_ADJUST) {
            target = GFX_MAX_ADJUST;
        }
        if (target < -GFX_MAX_ADJUST) {
            target = -GFX_MAX_ADJUST;
        }
        layer->bright = target;
    } else {
        long long target = layer->contrast + delta;
        if (target > GFX_MAX_ADJUST) {
            target = GFX_MAX_ADJUST;
        }
        if (target < -GFX_MAX_ADJUST) {
            target = -GFX_MAX_ADJUST;
        }
        layer->contrast = target;
    }
    long long mag = (delta < 0 ? -delta : delta) * layer->w;
    long long nudge = mag / 8;
    if (delta < 0) {
        layer->pixels += -nudge;
    } else {
        layer->pixels += nudge;
    }
    layer->rev += 1;
    return NULL;
}

const char *annotate_layer(Store *store, const char *ident, const char *tag, const char *font_tok, const char *shape) {
    Layer *layer = store_find(store, ident);
    if (layer == NULL) {
        return "NOENT";
    }
    if (!valid_token(tag) || !valid_token(shape)) {
        return "BADARGS";
    }
    long long font = 0;
    if (!parse_ranged(font_tok, 1, 99, &font)) {
        return "RANGE";
    }
    strncpy(layer->tag, tag, GFX_MAX_TOKEN);
    layer->tag[GFX_MAX_TOKEN] = '\0';
    strncpy(layer->shape, shape, GFX_MAX_TOKEN);
    layer->shape[GFX_MAX_TOKEN] = '\0';
    layer->font = font;
    layer->rev += 1;
    return NULL;
}

const char *apply_filter(Store *store, const char *ident, const char *kind) {
    Layer *layer = store_find(store, ident);
    if (layer == NULL) {
        return "NOENT";
    }
    if (strcmp(kind, "sharpen") != 0 && strcmp(kind, "blur") != 0 &&
        strcmp(kind, "sepia") != 0 && strcmp(kind, "invert") != 0) {
        return "BADARGS";
    }
    long long area = layer->w * layer->h;
    if (strcmp(kind, "sharpen") == 0) {
        layer->pixels += floor_div(layer->pixels, 10) + 1;
    } else if (strcmp(kind, "blur") == 0) {
        layer->pixels = floor_div(layer->pixels, 3);
    } else if (strcmp(kind, "sepia") == 0) {
        layer->pixels = floor_div(layer->pixels * 3, 2);
    } else {
        layer->pixels = area * 100 - layer->pixels;
        if (layer->pixels < 0) {
            layer->pixels = 0;
        }
    }
    layer->rev += 1;
    return NULL;
}
