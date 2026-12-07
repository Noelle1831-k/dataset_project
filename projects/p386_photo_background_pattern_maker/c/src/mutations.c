#include "app.h"

static const char *check_range(bool parsed, long long value, int low, int high) {
    if (!parsed) {
        return "ERR ARG";
    }
    if (value < low || value > high) {
        return "ERR RANGE";
    }
    return NULL;
}

void cmd_init(App *app, int argc, char **argv, char *out, size_t cap) {
    if (argc != 3) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    long long w = 0;
    long long h = 0;
    bool okw = parse_int(argv[1], &w);
    bool okh = parse_int(argv[2], &h);
    const char *bad = check_range(okw, w, 1, 4096);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(okh, h, 1, 4096);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    app->w = (int)w;
    app->h = (int)h;
    app->active = true;
    app->layer_count = 0;
    app->elem_count = 0;
    app->history_count = 0;
    out_printf(out, cap, "OK INIT %lld %lld\n", w, h);
}

void cmd_layer(App *app, int argc, char **argv, char *out, size_t cap) {
    if (argc != 7) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    if (!app->active) {
        snprintf(out, cap, "ERR STATE\n");
        return;
    }
    long long lid = 0;
    long long size = 0;
    long long opacity = 0;
    long long repeat = 0;
    long long color = 0;
    bool okl = parse_int(argv[1], &lid);
    int style = parse_style(argv[2]);
    bool okc = parse_color(argv[3], &color);
    bool oks = parse_int(argv[4], &size);
    bool oko = parse_int(argv[5], &opacity);
    bool okr = parse_int(argv[6], &repeat);
    const char *bad = check_range(okl, lid, 1, 9999);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(oks, size, 1, 64);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(oko, opacity, 0, 10000);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(okr, repeat, 1, 16);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    if (style < 0 || !okc) {
        snprintf(out, cap, "ERR ARG\n");
        return;
    }
    if (find_layer(app, (int)lid) >= 0) {
        snprintf(out, cap, "ERR DUP\n");
        return;
    }
    if (app->layer_count >= MAX_LAYERS) {
        snprintf(out, cap, "ERR FULL\n");
        return;
    }
    Layer layer;
    layer.id = (int)lid;
    layer.style = style;
    layer.color = color;
    layer.size = (int)size;
    layer.opacity = (int)opacity;
    layer.repeat = (int)repeat;
    add_layer(app, &layer);
    record_layer_add(app, &layer);
    out_printf(out, cap, "OK LAYER %d %lld\n", layer.id, net_area(app, &layer));
}

void cmd_elem(App *app, int argc, char **argv, char *out, size_t cap) {
    if (argc != 7) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    if (!app->active) {
        snprintf(out, cap, "ERR STATE\n");
        return;
    }
    long long eid = 0;
    long long lid = 0;
    long long x = 0;
    long long y = 0;
    long long w = 0;
    long long h = 0;
    bool oke = parse_int(argv[1], &eid);
    bool okl = parse_int(argv[2], &lid);
    bool okx = parse_int(argv[3], &x);
    bool oky = parse_int(argv[4], &y);
    bool okw = parse_int(argv[5], &w);
    bool okh = parse_int(argv[6], &h);
    const char *bad = check_range(oke, eid, 1, 99999);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    if (!okl) {
        snprintf(out, cap, "ERR ARG\n");
        return;
    }
    if (find_layer(app, (int)lid) < 0) {
        snprintf(out, cap, "ERR NOENT\n");
        return;
    }
    if (find_elem(app, (int)eid) >= 0) {
        snprintf(out, cap, "ERR DUP\n");
        return;
    }
    bad = check_range(okx, x, 0, 4095);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(oky, y, 0, 4095);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(okw, w, 1, 4096);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(okh, h, 1, 4096);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    if (!fits_canvas(app, (int)x, (int)y, (int)w, (int)h)) {
        snprintf(out, cap, "ERR RANGE\n");
        return;
    }
    if (app->elem_count >= MAX_ELEMS) {
        snprintf(out, cap, "ERR FULL\n");
        return;
    }
    Elem elem;
    elem.id = (int)eid;
    elem.layer = (int)lid;
    elem.x = (int)x;
    elem.y = (int)y;
    elem.w = (int)w;
    elem.h = (int)h;
    add_elem(app, &elem);
    record_elem_add(app, &elem);
    out_printf(out, cap, "OK ELEM %lld\n", eid);
}

void cmd_move(App *app, int argc, char **argv, char *out, size_t cap) {
    if (argc != 4) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    if (!app->active) {
        snprintf(out, cap, "ERR STATE\n");
        return;
    }
    long long eid = 0;
    long long x = 0;
    long long y = 0;
    bool oke = parse_int(argv[1], &eid);
    bool okx = parse_int(argv[2], &x);
    bool oky = parse_int(argv[3], &y);
    const char *bad = check_range(oke, eid, 1, 99999);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    int idx = find_elem(app, (int)eid);
    if (idx < 0) {
        snprintf(out, cap, "ERR NOENT\n");
        return;
    }
    bad = check_range(okx, x, 0, 4095);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    bad = check_range(oky, y, 0, 4095);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    Elem *elem = &app->elems[idx];
    if (!fits_canvas(app, (int)x, (int)y, elem->w, elem->h)) {
        snprintf(out, cap, "ERR RANGE\n");
        return;
    }
    record_move(app, elem, elem->x, elem->y);
    elem->x = (int)x;
    elem->y = (int)y;
    out_printf(out, cap, "OK MOVE %lld\n", eid);
}

void cmd_del(App *app, int argc, char **argv, char *out, size_t cap) {
    if (argc != 3) {
        snprintf(out, cap, "ERR SYNTAX\n");
        return;
    }
    if (!app->active) {
        snprintf(out, cap, "ERR STATE\n");
        return;
    }
    const char *kind = argv[1];
    long long eid = 0;
    bool oke = parse_int(argv[2], &eid);
    if (strcmp(kind, "layer") != 0 && strcmp(kind, "elem") != 0) {
        snprintf(out, cap, "ERR ARG\n");
        return;
    }
    const char *bad = check_range(oke, eid, 1, 99999);
    if (bad != NULL) {
        snprintf(out, cap, "%s\n", bad);
        return;
    }
    if (strcmp(kind, "elem") == 0) {
        int idx = find_elem(app, (int)eid);
        if (idx < 0) {
            snprintf(out, cap, "ERR NOENT\n");
            return;
        }
        Elem elem = app->elems[idx];
        record_elem_del(app, &elem, idx);
        remove_elem(app, (int)eid);
        out_printf(out, cap, "OK DEL elem %lld 1\n", eid);
        return;
    }
    int idx = find_layer(app, (int)eid);
    if (idx < 0) {
        snprintf(out, cap, "ERR NOENT\n");
        return;
    }
    Layer layer = app->layers[idx];
    Elem removed[MAX_ELEMS];
    int count = elems_for_layer(app, (int)eid, removed, MAX_ELEMS);
    int positions[MAX_ELEMS];
    for (int i = 0; i < count; i++) {
        positions[i] = find_elem(app, removed[i].id);
    }
    record_layer_del(app, &layer, idx, removed, positions, count);
    int dropped = remove_layer(app, (int)eid);
    out_printf(out, cap, "OK DEL layer %lld %d\n", eid, dropped);
}
