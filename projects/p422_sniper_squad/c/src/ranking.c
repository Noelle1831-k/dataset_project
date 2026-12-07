/* Deterministic ranking: score descending, identifier ascending. */

#include "app.h"

static int cmp_rank(const void *left, const void *right) {
    const Target *a = *(const Target *const *)left;
    const Target *b = *(const Target *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->id == b->id) {
        return 0;
    }
    return a->id < b->id ? -1 : 1;
}

void cmd_rank(Game *game, const Toks *toks, Lines *out) {
    if (!game->ready) {
        lines_err(out, "NO_INIT");
        return;
    }
    if (toks->count != 2) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    int k = 0;
    if (!parse_int(toks->items[1], &k) || !in_range(k, 1, MAX_RANK)) {
        lines_err(out, "RANGE");
        return;
    }
    Target *rows[MAX_TARGET_STORE];
    int count = 0;
    int i = 0;
    while (i < game->target_count) {
        rows[count] = &game->targets[i];
        count += 1;
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Target *), cmp_rank);
    int limit = k;
    if (limit > count) {
        limit = count;
    }
    lines_add(out, "RANK %d", limit);
    i = 0;
    while (i < limit) {
        Target *row = rows[i];
        lines_add(out, "%d %d %s %d", i + 1, row->id, row->name, row->score);
        i += 1;
    }
}
