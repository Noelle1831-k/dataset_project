#include "app.h"

static int cmp_rank(const void *pa, const void *pb) {
    const Item *a = *(const Item * const *)pa;
    const Item *b = *(const Item * const *)pb;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->year != b->year) {
        return b->year - a->year;
    }
    return strcmp(a->id, b->id);
}

void ranking_show(Store *st, const char *medium, int k) {
    Item *pool[MAX_ITEMS];
    int count = 0;
    for (int i = 0; i < st->size; i += 1) {
        if (is_star(medium) || strcmp(st->items[i]->medium, medium) == 0) {
            pool[count] = st->items[i];
            count += 1;
        }
    }
    qsort(pool, (size_t)count, sizeof(Item *), cmp_rank);
    int shown = count;
    if (shown > k) {
        shown = k;
    }
    printf("RANK %d\n", shown);
    for (int i = 0; i < shown; i += 1) {
        printf("POS %d %s %d %d\n", i + 1, pool[i]->id, pool[i]->score, pool[i]->year);
    }
}
