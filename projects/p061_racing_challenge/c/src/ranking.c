#include "app.h"

/* Leaderboard collection and deterministic insertion sorting. */

static bool rank_before(const RankRow *a, const RankRow *b) {
    if (a->total != b->total) {
        return a->total < b->total;
    }
    int cmp = strcmp(a->id, b->id);
    if (cmp != 0) {
        return cmp < 0;
    }
    return a->lap < b->lap;
}

int rank_collect(const Garage *garage, RankRow *rows, int cap) {
    int count = 0;
    for (int i = 0; i < garage->state.count; i += 1) {
        const Driver *drv = &garage->state.drivers[i];
        if (drv->best_total < 0 || count >= cap) {
            continue;
        }
        RankRow row;
        row.total = drv->best_total;
        row.lap = drv->best_lap;
        snprintf(row.id, sizeof(row.id), "%s", drv->id);
        int pos = count;
        while (pos > 0 && rank_before(&row, &rows[pos - 1])) {
            rows[pos] = rows[pos - 1];
            pos -= 1;
        }
        rows[pos] = row;
        count += 1;
    }
    return count;
}

void do_rank(const Garage *garage, const Tokens *tokens, Buffer *out) {
    int limit = DEFAULT_RANK_LIMIT;
    if (tokens->count == 2) {
        if (!parse_int(tokens->items[1], 1, 64, &limit)) {
            buf_add(out, "ERR BAD_LIMIT");
            return;
        }
    } else if (tokens->count != 1) {
        buf_add(out, "ERR SYNTAX");
        return;
    }
    RankRow rows[MAX_DRIVERS];
    int count = rank_collect(garage, rows, MAX_DRIVERS);
    int shown = count;
    if (shown > limit) {
        shown = limit;
    }
    buf_addf(out, "RANK %d", shown);
    for (int pos = 0; pos < shown; pos += 1) {
        buf_addf(out, "\n#%d %s %d %d", pos + 1, rows[pos].id,
                 rows[pos].total, rows[pos].lap);
    }
}
