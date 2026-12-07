/* State transitions: create, move, resize and delete with validation. */

#include "app.h"

static void set_id(Tile *tile, const char *tid) {
    int i = 0;
    while (tid[i] != '\0' && i < ID_MAX) {
        tile->tid[i] = tid[i];
        i += 1;
    }
    tile->tid[i] = '\0';
}

static const char *check_domain(long long w, long long h, long long border,
                                long long tone, long long z) {
    if (w < 1 || h < 1) {
        return "RANGE";
    }
    if (!in_range(border, 0, BORDER_MAX)) {
        return "RANGE";
    }
    if (!in_range(tone, 0, TONE_MAX)) {
        return "RANGE";
    }
    if (!in_range(z, 0, Z_MAX)) {
        return "RANGE";
    }
    return "OK";
}

const char *do_canvas(Store *st, long long w, long long h) {
    if (!in_range(w, 1, 20000) || !in_range(h, 1, 20000)) {
        return "RANGE";
    }
    if (store_count(st) > 0) {
        return "STATE";
    }
    st->cw = (int)w;
    st->ch = (int)h;
    return "OK";
}

const char *do_create(Store *st, const char *tid, long long x, long long y,
                      long long w, long long h, long long z, long long border,
                      long long tone) {
    Tile tile;
    const char *code = check_domain(w, h, border, tone, z);
    if (strcmp(code, "OK") != 0) {
        return code;
    }
    code = validate_box(x, y, w, h, st->cw, st->ch);
    if (strcmp(code, "OK") != 0) {
        return code;
    }
    if (store_has(st, tid)) {
        return "DUP";
    }
    memset(&tile, 0, sizeof(tile));
    set_id(&tile, tid);
    tile.x = (int)x;
    tile.y = (int)y;
    tile.w = (int)w;
    tile.h = (int)h;
    tile.z = (int)z;
    tile.border = (int)border;
    tile.tone = (int)tone;
    if (!store_add(st, &tile)) {
        return "STATE";
    }
    return "OK";
}

const char *do_move(Store *st, const char *tid, long long x, long long y) {
    Tile *tile = store_get(st, tid);
    const char *code = NULL;
    if (tile == NULL) {
        return "ID";
    }
    code = validate_box(x, y, tile->w, tile->h, st->cw, st->ch);
    if (strcmp(code, "OK") != 0) {
        return code;
    }
    tile->x = (int)x;
    tile->y = (int)y;
    return "OK";
}

const char *do_resize(Store *st, const char *tid, long long w, long long h,
                      long long border) {
    Tile *tile = NULL;
    const char *code = NULL;
    if (w < 1 || h < 1) {
        return "RANGE";
    }
    if (!in_range(border, 0, BORDER_MAX)) {
        return "RANGE";
    }
    tile = store_get(st, tid);
    if (tile == NULL) {
        return "ID";
    }
    code = validate_box(tile->x, tile->y, w, h, st->cw, st->ch);
    if (strcmp(code, "OK") != 0) {
        return code;
    }
    tile->w = (int)w;
    tile->h = (int)h;
    tile->border = (int)border;
    return "OK";
}

const char *do_delete(Store *st, const char *tid) {
    if (!store_has(st, tid)) {
        return "ID";
    }
    store_drop(st, tid);
    return "OK";
}
