#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Fighter *a = (const Fighter *)left;
    const Fighter *b = (const Fighter *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->elims != b->elims) {
        return a->elims > b->elims ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

int do_rank(ArenaState *st, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    Fighter ranked[CAPACITY];
    ParseResult limit;
    int total = 0;
    int shown;
    int i;
    if (toks->count != 2) {
        fmt_line(out[0], "ERR ARGS");
        return 1;
    }
    limit = parse_int(toks->items[1], 1, 64);
    if (!limit.ok) {
        fmt_line(out[0], "ERR RANGE");
        return 1;
    }
    for (i = 0; i < st->count; i += 1) {
        if (st->fighters[i].score > 0) {
            ranked[total] = st->fighters[i];
            total += 1;
        }
    }
    qsort(ranked, (size_t)total, sizeof(Fighter), compare_rank);
    shown = total;
    if (shown > limit.value) {
        shown = limit.value;
    }
    if (shown > max_out - 1) {
        shown = max_out - 1;
    }
    fmt_line(out[0], "RANK %d", shown);
    for (i = 0; i < shown; i += 1) {
        fmt_line(out[i + 1], "R %d %d %s %d %d", i + 1, ranked[i].id, ranked[i].team,
                 ranked[i].score, ranked[i].elims);
    }
    return shown + 1;
}
