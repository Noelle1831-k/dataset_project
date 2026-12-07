// State transitions: create, move, resize and delete with validation.

#include "app.hpp"

using namespace std;

namespace app {

static string check_domain(long long w, long long h, long long border,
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

string do_canvas(Store &st, long long w, long long h) {
    if (!in_range(w, 1, 20000) || !in_range(h, 1, 20000)) {
        return "RANGE";
    }
    if (store_count(st) > 0) {
        return "STATE";
    }
    st.cw = static_cast<int>(w);
    st.ch = static_cast<int>(h);
    return "OK";
}

string do_create(Store &st, const string &tid, long long x, long long y,
                 long long w, long long h, long long z, long long border,
                 long long tone) {
    string code = check_domain(w, h, border, tone, z);
    if (code != "OK") {
        return code;
    }
    code = validate_box(x, y, w, h, st.cw, st.ch);
    if (code != "OK") {
        return code;
    }
    if (store_has(st, tid)) {
        return "DUP";
    }
    Tile tile;
    tile.tid = tid;
    tile.x = static_cast<int>(x);
    tile.y = static_cast<int>(y);
    tile.w = static_cast<int>(w);
    tile.h = static_cast<int>(h);
    tile.z = static_cast<int>(z);
    tile.border = static_cast<int>(border);
    tile.tone = static_cast<int>(tone);
    store_add(st, tile);
    return "OK";
}

string do_move(Store &st, const string &tid, long long x, long long y) {
    Tile *tile = store_get(st, tid);
    if (tile == NULL) {
        return "ID";
    }
    string code = validate_box(x, y, tile->w, tile->h, st.cw, st.ch);
    if (code != "OK") {
        return code;
    }
    tile->x = static_cast<int>(x);
    tile->y = static_cast<int>(y);
    return "OK";
}

string do_resize(Store &st, const string &tid, long long w, long long h,
                 long long border) {
    if (w < 1 || h < 1) {
        return "RANGE";
    }
    if (!in_range(border, 0, BORDER_MAX)) {
        return "RANGE";
    }
    Tile *tile = store_get(st, tid);
    if (tile == NULL) {
        return "ID";
    }
    string code = validate_box(tile->x, tile->y, w, h, st.cw, st.ch);
    if (code != "OK") {
        return code;
    }
    tile->w = static_cast<int>(w);
    tile->h = static_cast<int>(h);
    tile->border = static_cast<int>(border);
    return "OK";
}

string do_delete(Store &st, const string &tid) {
    if (!store_has(st, tid)) {
        return "ID";
    }
    store_drop(st, tid);
    return "OK";
}

Snapshot take_snapshot(const Store &st, const string &tid) {
    Snapshot snap;
    snap.has = false;
    const Tile *tile = store_find(st, tid);
    if (tile != NULL) {
        snap.has = true;
        snap.tile = *tile;
    }
    return snap;
}

}
