#include "app.h"

void record_place(Store *st, int pid, int r, int c, char tile, int gain) {
    if (st->hist_len >= MAX_HISTORY) {
        return;
    }
    Action *entry = &st->history[st->hist_len];
    entry->kind = 'P';
    entry->pid = pid;
    entry->r = r;
    entry->c = c;
    entry->tile = tile;
    entry->delta = gain;
    st->hist_len += 1;
}

void record_remove(Store *st, int pid, int r, int c, char tile, int delta) {
    if (st->hist_len >= MAX_HISTORY) {
        return;
    }
    Action *entry = &st->history[st->hist_len];
    entry->kind = 'R';
    entry->pid = pid;
    entry->r = r;
    entry->c = c;
    entry->tile = tile;
    entry->delta = delta;
    st->hist_len += 1;
}

int history_depth(const Store *st) {
    return st->hist_len;
}

void undo_last(Store *st, char *out) {
    if (st->hist_len == 0) {
        strcpy(out, "ERR NO_UNDO");
        return;
    }
    st->hist_len -= 1;
    Action entry = st->history[st->hist_len];
    if (entry.kind == 'P') {
        store_clear_cell(st, entry.r, entry.c);
        st->counts[entry.pid] -= 1;
        store_bump(st, entry.pid, -entry.delta);
        st->played -= 1;
    } else {
        store_set_cell(st, entry.r, entry.c, entry.tile, entry.pid);
        st->counts[entry.pid] += 1;
        store_bump(st, entry.pid, -entry.delta);
    }
    st->undone += 1;
    snprintf(out, OUT_SIZE, "OK %d", st->undone);
}

void cmd_undo(Store *st, char **args, int argc, char *out) {
    (void)args;
    if (argc != 0) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    if (st->n_players == 0) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    undo_last(st, out);
}
