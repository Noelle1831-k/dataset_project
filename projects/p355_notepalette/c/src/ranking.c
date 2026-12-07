#include "app.h"

typedef struct {
    int score;
    int count;
    int pid;
} Row;

static int cmp_row(const void *a, const void *b) {
    const Row *x = (const Row *)a;
    const Row *y = (const Row *)b;
    if (x->score != y->score) {
        return x->score > y->score ? -1 : 1;
    }
    if (x->count != y->count) {
        return x->count > y->count ? -1 : 1;
    }
    if (x->pid != y->pid) {
        return x->pid < y->pid ? -1 : 1;
    }
    return 0;
}

void rank_handle(Store *st, const Tokens *t) {
    if (!arity(t, 1, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    if (!parse_uint(t->tok[1], 1, 999999, &limit)) {
        printf("ERR ARGS\n");
        return;
    }
    if (st->count == 0) {
        printf("NONE\n");
        return;
    }
    Row *rows = (Row *)malloc((size_t)st->count * sizeof(Row));
    if (rows == NULL) {
        printf("NONE\n");
        return;
    }
    int n = 0;
    int i = 0;
    while (i < st->count) {
        Palette *pal = &st->items[i];
        Stats s = palette_stats(pal);
        rows[n].score = score_of(&s);
        rows[n].count = s.n;
        rows[n].pid = pal->id;
        n += 1;
        i += 1;
    }
    qsort(rows, (size_t)n, sizeof(Row), cmp_row);
    int pos = 1;
    i = 0;
    while (i < n) {
        if (pos > limit) {
            break;
        }
        printf("R %d %d %d %d\n", pos, rows[i].pid, rows[i].score, rows[i].count);
        pos += 1;
        i += 1;
    }
    free(rows);
}
