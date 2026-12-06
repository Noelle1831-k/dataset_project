#include "app.h"

int history_depth(const History *history) {
    return history->depth;
}

void history_push(History *history, Store *store) {
    if (history->depth >= MAX_HIST) {
        int move;
        for (move = 0; move + 1 < history->depth; move++) {
            history->snaps[move] = history->snaps[move + 1];
        }
        history->depth--;
    }
    store_snapshot(store, &history->snaps[history->depth]);
    history->depth++;
}

void history_drop(History *history) {
    if (history->depth > 0) {
        history->depth--;
    }
}

int history_undo(History *history, Store *store, int steps) {
    int index;
    Store saved;
    if (steps < 1 || steps > history->depth) {
        return -1;
    }
    index = history->depth - steps;
    saved = history->snaps[index];
    history->depth = index;
    store_restore(store, &saved);
    return history->depth;
}

static int all_digits(const char *text) {
    size_t index;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    for (index = 0; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
    }
    return 1;
}

void do_undo(Store *store, History *history, char **args, int argc) {
    long steps = 1;
    int left;
    if (argc == 1) {
        if (!all_digits(args[0])) {
            out_err("NUM");
            return;
        }
        steps = strtol(args[0], NULL, 10);
        if (steps < 1 || steps > MAX_HIST) {
            out_err("NUM");
            return;
        }
    } else if (argc != 0) {
        out_err("ARGS");
        return;
    }
    left = history_undo(history, store, (int)steps);
    if (left < 0) {
        out_err("UNDO");
        return;
    }
    printf("OK UNDO %ld %d\n", steps, left);
}
