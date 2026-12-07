#include "app.h"

void history_init(History *history) {
    history->count = 0;
    history->limit = HISTORY_LIMIT;
}

void history_push(History *history, const Store *store) {
    int i = 0;
    if (history->count >= history->limit) {
        while (i + 1 < history->count) {
            history->snaps[i] = history->snaps[i + 1];
            i += 1;
        }
        history->count -= 1;
    }
    history->snaps[history->count] = *store;
    history->count += 1;
}

void history_drop(History *history) {
    if (history->count > 0) {
        history->count -= 1;
    }
}

int history_rollback(History *history, Store *store, int steps) {
    int used = 0;
    while (used < steps && history->count > 0) {
        history->count -= 1;
        *store = history->snaps[history->count];
        used += 1;
    }
    return used;
}

int do_undo(Store *store, History *history, const Tokens *tokens, Out *out) {
    int steps = 1;
    int used = 0;
    char buf[OUT_WIDTH];
    out_reset(out);
    if (!parse_count(tokens, 1, 2)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    if (tokens->count == 2) {
        if (!parse_integer(tokens->word[1], &steps)) {
            out_line(out, ERR_NUM);
            return 0;
        }
    }
    if (!in_range(steps, 1, 32)) {
        out_line(out, ERR_RANGE);
        return 0;
    }
    if (history->count == 0) {
        out_line(out, ERR_EMPTY);
        return 0;
    }
    used = history_rollback(history, store, steps);
    snprintf(buf, sizeof(buf), "OK UNDO %d", used);
    out_line(out, buf);
    return 1;
}
