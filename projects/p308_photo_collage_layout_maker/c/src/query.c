#include "app.h"

static int compare_id(const void *a, const void *b) {
    const Item *left = (const Item *)a;
    const Item *right = (const Item *)b;
    return strcmp(left->id, right->id);
}

void query_handle(State *st, const Tokens *ts) {
    if (!(ts->n == 1 || ts->n == 2)) {
        printf("ERR E_SYNTAX\n");
        return;
    }
    if (!st->ready) {
        printf("ERR E_STATE\n");
        return;
    }
    int effect = -1;
    if (ts->n == 2 && strcmp(ts->tok[1], "-") != 0) {
        int value = 0;
        if (!to_int(ts->tok[1], &value)) {
            printf("ERR E_ARG\n");
            return;
        }
        if (!in_range(value, 0, MAX_EFFECT)) {
            printf("ERR E_ARG\n");
            return;
        }
        effect = value;
    }
    Item rows[MAX_PHOTOS];
    int count = 0;
    int i = 0;
    while (i < st->count) {
        const Item *it = &st->items[i];
        if (effect >= 0 && it->effect != effect) {
            i += 1;
            continue;
        }
        rows[count] = *it;
        count += 1;
        i += 1;
    }
    if (count > 1) {
        qsort(rows, (size_t)count, sizeof(Item), compare_id);
    }
    printf("LIST %d\n", count);
    i = 0;
    while (i < count) {
        const Item *it = &rows[i];
        printf("%s %d %d %d %d %d %d %d\n", it->id, it->x, it->y,
               it->w, it->h, it->border, it->effect, it->w * it->h);
        i += 1;
    }
}
