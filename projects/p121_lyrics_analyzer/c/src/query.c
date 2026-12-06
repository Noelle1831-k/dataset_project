#include "app.h"

static int compare_list(const void *left, const void *right) {
    const Song *a = *(const Song *const *)left;
    const Song *b = *(const Song *const *)right;
    if (a->nwords != b->nwords) {
        return b->nwords - a->nwords;
    }
    return strcmp(a->id, b->id);
}

void do_list(Store *store, char **args, int argc) {
    Song *all[MAX_SONGS];
    Song *picked[MAX_SONGS];
    long low = 0;
    long high = 0;
    int total;
    int chosen = 0;
    int index;
    if (argc != 2) {
        out_err("ARGS");
        return;
    }
    if (!parse_nonneg(args[0], &low) || !parse_nonneg(args[1], &high)) {
        out_err("NUM");
        return;
    }
    if (low > high) {
        out_err("RANGE");
        return;
    }
    total = store_all(store, all);
    for (index = 0; index < total; index++) {
        if (all[index]->nwords >= low && all[index]->nwords <= high) {
            picked[chosen] = all[index];
            chosen++;
        }
    }
    if (chosen > 1) {
        qsort(picked, (size_t)chosen, sizeof(Song *), compare_list);
    }
    if (chosen == 0) {
        printf("LIST EMPTY\n");
        return;
    }
    for (index = 0; index < chosen; index++) {
        printf("LIST %s %d %d\n", picked[index]->id, picked[index]->nwords,
               sentiment(picked[index]));
    }
}
