#include "app.h"

int rank_before(const Scale *a, const Scale *b) {
    if (a->ndeg != b->ndeg) {
        return a->ndeg > b->ndeg;
    }
    int sa = scale_span(a);
    int sb = scale_span(b);
    if (sa != sb) {
        return sa > sb;
    }
    if (a->root != b->root) {
        return a->root < b->root;
    }
    return strcmp(a->id, b->id) < 0;
}

static void rank_sort(Scale *rows, int count) {
    for (int index = 1; index < count; index += 1) {
        Scale key = rows[index];
        int slot = index - 1;
        while (slot >= 0 && rank_before(&key, &rows[slot])) {
            rows[slot + 1] = rows[slot];
            slot -= 1;
        }
        rows[slot + 1] = key;
    }
}

void rank_top(State *st, const Tokens *t) {
    if (t->ntok != 2) {
        out_err("SYNTAX");
        return;
    }
    const char *err = NULL;
    int limit = cli_ranged(t, 1, 1, 50, &err);
    if (err != NULL) {
        out_err(err);
        return;
    }
    Scale rows[MAX_SCALES];
    int count = st->nscales;
    for (int index = 0; index < count; index += 1) {
        rows[index] = st->scales[index];
    }
    rank_sort(rows, count);
    int selected = limit < count ? limit : count;
    for (int index = 0; index < selected; index += 1) {
        Scale *scale = &rows[index];
        printf("RANK %d %s %d %d\n", index + 1, scale->id, scale->ndeg, scale_span(scale));
    }
    printf("TOP %d\n", selected);
}
