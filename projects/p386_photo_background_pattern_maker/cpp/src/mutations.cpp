#include "app.hpp"

static string check_range(bool parsed, long long value, int low, int high) {
    if (!parsed) {
        return "ERR ARG";
    }
    if (value < low || value > high) {
        return "ERR RANGE";
    }
    return "";
}

vector<string> cmd_init(App &app, const vector<string> &toks) {
    if (toks.size() != 3) {
        return {"ERR SYNTAX"};
    }
    long long w = 0;
    long long h = 0;
    bool okw = parse_int(toks[1], w);
    bool okh = parse_int(toks[2], h);
    string bad = check_range(okw, w, 1, 4096);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(okh, h, 1, 4096);
    if (!bad.empty()) {
        return {bad};
    }
    app.w = (int)w;
    app.h = (int)h;
    app.active = true;
    app.layers.clear();
    app.elems.clear();
    app.history.clear();
    return {"OK INIT " + to_string(w) + " " + to_string(h)};
}

vector<string> cmd_layer(App &app, const vector<string> &toks) {
    if (toks.size() != 7) {
        return {"ERR SYNTAX"};
    }
    if (!app.active) {
        return {"ERR STATE"};
    }
    long long lid = 0;
    long long size = 0;
    long long opacity = 0;
    long long repeat = 0;
    long long color = 0;
    bool okl = parse_int(toks[1], lid);
    int style = parse_style(toks[2]);
    bool okc = parse_color(toks[3], color);
    bool oks = parse_int(toks[4], size);
    bool oko = parse_int(toks[5], opacity);
    bool okr = parse_int(toks[6], repeat);
    string bad = check_range(okl, lid, 1, 9999);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(oks, size, 1, 64);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(oko, opacity, 0, 10000);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(okr, repeat, 1, 16);
    if (!bad.empty()) {
        return {bad};
    }
    if (style < 0 || !okc) {
        return {"ERR ARG"};
    }
    if (find_layer(app, (int)lid) >= 0) {
        return {"ERR DUP"};
    }
    if ((int)app.layers.size() >= MAX_LAYERS) {
        return {"ERR FULL"};
    }
    Layer layer;
    layer.id = (int)lid;
    layer.style = style;
    layer.color = color;
    layer.size = (int)size;
    layer.opacity = (int)opacity;
    layer.repeat = (int)repeat;
    add_layer(app, layer);
    record_layer_add(app, layer);
    return {"OK LAYER " + to_string(lid) + " " + to_string(net_area(app, layer))};
}

vector<string> cmd_elem(App &app, const vector<string> &toks) {
    if (toks.size() != 7) {
        return {"ERR SYNTAX"};
    }
    if (!app.active) {
        return {"ERR STATE"};
    }
    long long eid = 0;
    long long lid = 0;
    long long x = 0;
    long long y = 0;
    long long w = 0;
    long long h = 0;
    bool oke = parse_int(toks[1], eid);
    bool okl = parse_int(toks[2], lid);
    bool okx = parse_int(toks[3], x);
    bool oky = parse_int(toks[4], y);
    bool okw = parse_int(toks[5], w);
    bool okh = parse_int(toks[6], h);
    string bad = check_range(oke, eid, 1, 99999);
    if (!bad.empty()) {
        return {bad};
    }
    if (!okl) {
        return {"ERR ARG"};
    }
    if (find_layer(app, (int)lid) < 0) {
        return {"ERR NOENT"};
    }
    if (find_elem(app, (int)eid) >= 0) {
        return {"ERR DUP"};
    }
    bad = check_range(okx, x, 0, 4095);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(oky, y, 0, 4095);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(okw, w, 1, 4096);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(okh, h, 1, 4096);
    if (!bad.empty()) {
        return {bad};
    }
    if (!fits_canvas(app, (int)x, (int)y, (int)w, (int)h)) {
        return {"ERR RANGE"};
    }
    if ((int)app.elems.size() >= MAX_ELEMS) {
        return {"ERR FULL"};
    }
    Elem elem;
    elem.id = (int)eid;
    elem.layer = (int)lid;
    elem.x = (int)x;
    elem.y = (int)y;
    elem.w = (int)w;
    elem.h = (int)h;
    add_elem(app, elem);
    record_elem_add(app, elem);
    return {"OK ELEM " + to_string(eid)};
}

vector<string> cmd_move(App &app, const vector<string> &toks) {
    if (toks.size() != 4) {
        return {"ERR SYNTAX"};
    }
    if (!app.active) {
        return {"ERR STATE"};
    }
    long long eid = 0;
    long long x = 0;
    long long y = 0;
    bool oke = parse_int(toks[1], eid);
    bool okx = parse_int(toks[2], x);
    bool oky = parse_int(toks[3], y);
    string bad = check_range(oke, eid, 1, 99999);
    if (!bad.empty()) {
        return {bad};
    }
    int idx = find_elem(app, (int)eid);
    if (idx < 0) {
        return {"ERR NOENT"};
    }
    bad = check_range(okx, x, 0, 4095);
    if (!bad.empty()) {
        return {bad};
    }
    bad = check_range(oky, y, 0, 4095);
    if (!bad.empty()) {
        return {bad};
    }
    Elem &elem = app.elems[idx];
    if (!fits_canvas(app, (int)x, (int)y, elem.w, elem.h)) {
        return {"ERR RANGE"};
    }
    record_move(app, elem, elem.x, elem.y);
    elem.x = (int)x;
    elem.y = (int)y;
    return {"OK MOVE " + to_string(eid)};
}

vector<string> cmd_del(App &app, const vector<string> &toks) {
    if (toks.size() != 3) {
        return {"ERR SYNTAX"};
    }
    if (!app.active) {
        return {"ERR STATE"};
    }
    string kind = toks[1];
    long long eid = 0;
    bool oke = parse_int(toks[2], eid);
    if (kind != "layer" && kind != "elem") {
        return {"ERR ARG"};
    }
    string bad = check_range(oke, eid, 1, 99999);
    if (!bad.empty()) {
        return {bad};
    }
    if (kind == "elem") {
        int idx = find_elem(app, (int)eid);
        if (idx < 0) {
            return {"ERR NOENT"};
        }
        Elem elem = app.elems[idx];
        record_elem_del(app, elem, idx);
        remove_elem(app, (int)eid);
        return {"OK DEL elem " + to_string(eid) + " 1"};
    }
    int idx = find_layer(app, (int)eid);
    if (idx < 0) {
        return {"ERR NOENT"};
    }
    Layer layer = app.layers[idx];
    vector<Elem> elems = elems_for_layer(app, (int)eid);
    vector<int> positions;
    for (size_t i = 0; i < elems.size(); i++) {
        positions.push_back(find_elem(app, elems[i].id));
    }
    record_layer_del(app, layer, idx, elems, positions);
    int removed = remove_layer(app, (int)eid);
    return {"OK DEL layer " + to_string(eid) + " " + to_string(removed)};
}
