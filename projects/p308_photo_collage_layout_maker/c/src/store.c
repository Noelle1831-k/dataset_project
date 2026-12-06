#include "app.h"

void state_new(State *st) {
    st->ready = 0;
    st->cw = 0;
    st->ch = 0;
    st->count = 0;
    st->hcount = 0;
}

void reset_state(State *st, int cw, int ch) {
    st->ready = 1;
    st->cw = cw;
    st->ch = ch;
    st->count = 0;
    st->hcount = 0;
}

int find_index(const State *st, const char *pid) {
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->items[i].id, pid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int overlaps(const State *st, int x, int y, int w, int h, const char *ignore) {
    int i = 0;
    while (i < st->count) {
        const Item *it = &st->items[i];
        int skip = 0;
        if (ignore != NULL && strcmp(it->id, ignore) == 0) {
            skip = 1;
        }
        if (!skip) {
            if (x < it->x + it->w && it->x < x + w) {
                if (y < it->y + it->h && it->y < y + h) {
                    return 1;
                }
            }
        }
        i += 1;
    }
    return 0;
}

int fit_position(const State *st, int w, int h, int *out_x, int *out_y) {
    int yy = 0;
    while (yy < st->ch) {
        if (yy + h > st->ch) {
            break;
        }
        int xx = 0;
        while (xx < st->cw) {
            if (xx + w > st->cw) {
                break;
            }
            if (!overlaps(st, xx, yy, w, h, NULL)) {
                *out_x = xx;
                *out_y = yy;
                return 1;
            }
            xx += 1;
        }
        yy += 1;
    }
    return 0;
}

void make_item(Item *item, const char *pid, int x, int y, int w, int h) {
    memset(item, 0, sizeof(Item));
    int i = 0;
    while (pid[i] != '\0' && i < ID_CAP - 1) {
        item->id[i] = pid[i];
        i += 1;
    }
    item->id[i] = '\0';
    item->x = x;
    item->y = y;
    item->w = w;
    item->h = h;
    item->border = 0;
    item->effect = 0;
}

void append_item(State *st, const Item *item) {
    if (st->count < MAX_PHOTOS) {
        st->items[st->count] = *item;
        st->count += 1;
    }
}

void remove_at(State *st, int idx) {
    int i = idx;
    while (i + 1 < st->count) {
        st->items[i] = st->items[i + 1];
        i += 1;
    }
    st->count -= 1;
}

void restore_items(State *st, const Item *items, int count) {
    int i = 0;
    while (i < count) {
        st->items[i] = items[i];
        i += 1;
    }
    st->count = count;
}
