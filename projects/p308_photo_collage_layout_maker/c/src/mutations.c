#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_canvas(State *st, const Tokens *ts) {
    if (ts->n != 3) {
        fail("E_SYNTAX");
        return;
    }
    int cw = 0;
    int ch = 0;
    if (!to_int(ts->tok[1], &cw) || !to_int(ts->tok[2], &ch)) {
        fail("E_ARG");
        return;
    }
    if (!in_range(cw, 1, MAX_W) || !in_range(ch, 1, MAX_H)) {
        fail("E_ARG");
        return;
    }
    reset_state(st, cw, ch);
    printf("OK CANVAS %d %d\n", cw, ch);
}

void cmd_add(State *st, const Tokens *ts) {
    if (!(ts->n == 4 || ts->n == 6)) {
        fail("E_SYNTAX");
        return;
    }
    if (!valid_id(ts->tok[1])) {
        fail("E_ID");
        return;
    }
    if (!st->ready) {
        fail("E_STATE");
        return;
    }
    int w = 0;
    int h = 0;
    if (!to_int(ts->tok[2], &w) || !to_int(ts->tok[3], &h)) {
        fail("E_ARG");
        return;
    }
    if (w < 1 || h < 1) {
        fail("E_ARG");
        return;
    }
    if (w > st->cw || h > st->ch) {
        fail("E_BOUNDS");
        return;
    }
    if (st->count >= MAX_PHOTOS) {
        fail("E_LIMIT");
        return;
    }
    if (find_index(st, ts->tok[1]) >= 0) {
        fail("E_DUP");
        return;
    }
    int x = 0;
    int y = 0;
    if (ts->n == 6) {
        if (!to_int(ts->tok[4], &x) || !to_int(ts->tok[5], &y)) {
            fail("E_ARG");
            return;
        }
        if (x < 0 || y < 0 || x + w > st->cw || y + h > st->ch) {
            fail("E_BOUNDS");
            return;
        }
        if (overlaps(st, x, y, w, h, NULL)) {
            fail("E_OVERLAP");
            return;
        }
    } else {
        if (!fit_position(st, w, h, &x, &y)) {
            fail("E_FIT");
            return;
        }
    }
    history_push(st);
    Item item;
    make_item(&item, ts->tok[1], x, y, w, h);
    append_item(st, &item);
    printf("OK ADD %s %d %d\n", ts->tok[1], x, y);
}

void cmd_move(State *st, const Tokens *ts) {
    if (!(ts->n == 4 || ts->n == 6)) {
        fail("E_SYNTAX");
        return;
    }
    if (!valid_id(ts->tok[1])) {
        fail("E_ID");
        return;
    }
    if (!st->ready) {
        fail("E_STATE");
        return;
    }
    int idx = find_index(st, ts->tok[1]);
    if (idx < 0) {
        fail("E_MISSING");
        return;
    }
    int x = 0;
    int y = 0;
    if (!to_int(ts->tok[2], &x) || !to_int(ts->tok[3], &y)) {
        fail("E_ARG");
        return;
    }
    int w = st->items[idx].w;
    int h = st->items[idx].h;
    if (ts->n == 6) {
        int nw = 0;
        int nh = 0;
        if (!to_int(ts->tok[4], &nw) || !to_int(ts->tok[5], &nh)) {
            fail("E_ARG");
            return;
        }
        if (nw < 1 || nh < 1) {
            fail("E_ARG");
            return;
        }
        w = nw;
        h = nh;
    }
    if (x < 0 || y < 0 || x + w > st->cw || y + h > st->ch) {
        fail("E_BOUNDS");
        return;
    }
    if (overlaps(st, x, y, w, h, ts->tok[1])) {
        fail("E_OVERLAP");
        return;
    }
    history_push(st);
    Item *item = &st->items[idx];
    item->x = x;
    item->y = y;
    item->w = w;
    item->h = h;
    printf("OK MOVE %s %d %d %d %d\n", ts->tok[1], x, y, w, h);
}

void cmd_style(State *st, const Tokens *ts) {
    if (ts->n != 4) {
        fail("E_SYNTAX");
        return;
    }
    if (!valid_id(ts->tok[1])) {
        fail("E_ID");
        return;
    }
    if (!st->ready) {
        fail("E_STATE");
        return;
    }
    int border = 0;
    int effect = 0;
    if (!to_int(ts->tok[2], &border) || !to_int(ts->tok[3], &effect)) {
        fail("E_ARG");
        return;
    }
    if (!in_range(border, 0, MAX_BORDER) || !in_range(effect, 0, MAX_EFFECT)) {
        fail("E_ARG");
        return;
    }
    int idx = find_index(st, ts->tok[1]);
    if (idx < 0) {
        fail("E_MISSING");
        return;
    }
    history_push(st);
    st->items[idx].border = border;
    st->items[idx].effect = effect;
    printf("OK STYLE %s %d %d\n", ts->tok[1], border, effect);
}

void cmd_remove(State *st, const Tokens *ts) {
    if (ts->n != 2) {
        fail("E_SYNTAX");
        return;
    }
    if (!valid_id(ts->tok[1])) {
        fail("E_ID");
        return;
    }
    if (!st->ready) {
        fail("E_STATE");
        return;
    }
    int idx = find_index(st, ts->tok[1]);
    if (idx < 0) {
        fail("E_MISSING");
        return;
    }
    history_push(st);
    remove_at(st, idx);
    printf("OK REMOVE %s\n", ts->tok[1]);
}

int mutations_apply(State *st, const char *cmd, const Tokens *ts) {
    if (strcmp(cmd, "CANVAS") == 0) {
        cmd_canvas(st, ts);
        return 1;
    }
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(st, ts);
        return 1;
    }
    if (strcmp(cmd, "MOVE") == 0) {
        cmd_move(st, ts);
        return 1;
    }
    if (strcmp(cmd, "STYLE") == 0) {
        cmd_style(st, ts);
        return 1;
    }
    if (strcmp(cmd, "REMOVE") == 0) {
        cmd_remove(st, ts);
        return 1;
    }
    return 0;
}
