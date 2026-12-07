#include "app.h"

static void show_one(const Palette *pal) {
    Stats st = palette_stats(pal);
    printf("P %d %s %s %d\n", pal->id, pal->name, pal->cat, st.n);
    int i = 0;
    while (i < pal->count) {
        const Color *col = &pal->colors[i];
        const char *note = col->note[0] == '\0' ? "-" : col->note;
        printf("C %d %s %s %d %d\n", i, col->hex, note, lum_of(col), hue_of(col));
        i += 1;
    }
}

static void show_all(Store *st) {
    if (st->count == 0) {
        printf("NONE\n");
        return;
    }
    int *ids = (int *)malloc((size_t)st->count * sizeof(int));
    if (ids == NULL) {
        printf("NONE\n");
        return;
    }
    int n = store_ids(st, ids, st->count);
    int i = 0;
    while (i < n) {
        Palette *pal = store_get(st, ids[i]);
        if (pal != NULL) {
            Stats stx = palette_stats(pal);
            printf("L %d %s %d %d\n", ids[i], pal->cat, stx.n, stx.avg);
        }
        i += 1;
    }
    free(ids);
}

void query_handle(Store *st, const Tokens *t) {
    if (!arity(t, 1, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    char target[TOKEN_LEN];
    upper_copy(t->tok[1], target, sizeof(target));
    if (strcmp(target, "ALL") == 0) {
        show_all(st);
        return;
    }
    int pid = 0;
    if (!parse_uint(t->tok[1], 1, 999999, &pid)) {
        printf("ERR ARGS\n");
        return;
    }
    Palette *pal = store_get(st, pid);
    if (pal == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    show_one(pal);
}
