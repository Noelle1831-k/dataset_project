#include "app.h"

int rank_compare(const Survivor *a, const Survivor *b) {
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->hp != b->hp) {
        return a->hp > b->hp ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

static int compare_rank(const void *left, const void *right) {
    const Survivor *a = *(const Survivor *const *)left;
    const Survivor *b = *(const Survivor *const *)right;
    return rank_compare(a, b);
}

int cmd_rank(World *w, char **tok, int n, Buffer *out, const char **err) {
    int k = 0;
    int i = 0;
    int rows = 0;
    Survivor *ordered[MAX_SURVIVORS];
    if (!require_tokens(n, 2, err)) {
        return 0;
    }
    if (!parse_int(tok[1], &k, err)) {
        return 0;
    }
    if (k <= 0) {
        *err = "ARG";
        return 0;
    }
    while (i < w->count) {
        ordered[i] = &w->survivors[i];
        i += 1;
    }
    qsort(ordered, (size_t)w->count, sizeof(Survivor *), compare_rank);
    rows = k < w->count ? k : w->count;
    buffer_add(out, "RANK ");
    buffer_add_int(out, rows);
    for (i = 0; i < rows; ++i) {
        buffer_add(out, "\nR ");
        buffer_add_int(out, i + 1);
        buffer_add(out, " ");
        buffer_add(out, ordered[i]->sid);
        buffer_add(out, " ");
        buffer_add_int(out, ordered[i]->score);
        buffer_add(out, " ");
        buffer_add_int(out, ordered[i]->hp);
        buffer_add(out, " ");
        buffer_add_int(out, ordered[i]->zone);
    }
    return 1;
}
