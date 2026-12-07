#include "app.h"

static int hex_digit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    return c - 'A' + 10;
}

void rgb_of(const char *hx, int *r, int *g, int *b) {
    *r = hex_digit(hx[0]) * 16 + hex_digit(hx[1]);
    *g = hex_digit(hx[2]) * 16 + hex_digit(hx[3]);
    *b = hex_digit(hx[4]) * 16 + hex_digit(hx[5]);
}

int lum_of(int r, int g, int b) {
    return (299 * r + 587 * g + 114 * b) / 1000;
}

int gradient_find(const Store *store, const char *gid) {
    int i;
    for (i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].gid, gid) == 0) {
            return i;
        }
    }
    return -1;
}

int store_create(Store *store, const char *gid, int type, int angle, int opacity) {
    Gradient *g;
    if (store->count >= MAX_GRADIENTS) {
        return -1;
    }
    g = &store->items[store->count];
    strncpy(g->gid, gid, ID_MAX);
    g->gid[ID_MAX] = '\0';
    g->type = type;
    g->angle = angle;
    g->opacity = opacity;
    g->stop_count = 0;
    store->count += 1;
    return store->count - 1;
}

int store_remove(Store *store, const char *gid) {
    int idx = gradient_find(store, gid);
    int i;
    if (idx < 0) {
        return 0;
    }
    for (i = idx; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return 1;
}

void store_snapshot(const Store *store, Snapshot *snap) {
    int i;
    snap->count = store->count;
    for (i = 0; i < store->count; i += 1) {
        snap->items[i] = store->items[i];
    }
}

void store_restore(Store *store, const Snapshot *snap) {
    int i;
    store->count = snap->count;
    for (i = 0; i < snap->count; i += 1) {
        store->items[i] = snap->items[i];
    }
}

int stop_index(const Gradient *g, int pos) {
    int i;
    for (i = 0; i < g->stop_count; i += 1) {
        if (g->stops[i].pos == pos) {
            return i;
        }
    }
    return -1;
}

int put_stop(Gradient *g, int pos, const char *hx) {
    int idx = stop_index(g, pos);
    int r = 0;
    int gv = 0;
    int b = 0;
    rgb_of(hx, &r, &gv, &b);
    if (idx >= 0) {
        g->stops[idx].r = r;
        g->stops[idx].g = gv;
        g->stops[idx].b = b;
        return 0;
    }
    if (g->stop_count >= MAX_STOPS) {
        return -1;
    }
    g->stops[g->stop_count].pos = pos;
    g->stops[g->stop_count].r = r;
    g->stops[g->stop_count].g = gv;
    g->stops[g->stop_count].b = b;
    g->stop_count += 1;
    return 1;
}

int stop_count(const Gradient *g) {
    return g->stop_count;
}

int span_width(const Gradient *g) {
    int low;
    int high;
    int i;
    if (g->stop_count < 2) {
        return 0;
    }
    low = g->stops[0].pos;
    high = low;
    for (i = 1; i < g->stop_count; i += 1) {
        if (g->stops[i].pos < low) {
            low = g->stops[i].pos;
        }
        if (g->stops[i].pos > high) {
            high = g->stops[i].pos;
        }
    }
    return high - low;
}

int mean_lum(const Gradient *g) {
    int total = 0;
    int i;
    if (g->stop_count == 0) {
        return 0;
    }
    for (i = 0; i < g->stop_count; i += 1) {
        const Stop *s = &g->stops[i];
        total += lum_of(s->r, s->g, s->b);
    }
    return total / g->stop_count;
}

void sorted_stops(const Gradient *g, Stop *out) {
    int i;
    for (i = 0; i < g->stop_count; i += 1) {
        out[i] = g->stops[i];
    }
    for (i = 1; i < g->stop_count; i += 1) {
        Stop key = out[i];
        int j = i - 1;
        while (j >= 0 && out[j].pos > key.pos) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
}
