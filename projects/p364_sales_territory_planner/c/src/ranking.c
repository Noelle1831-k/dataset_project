#include "app.h"

static int rank_order(const void *left, const void *right) {
    const Territory *a = *(Territory *const *)left;
    const Territory *b = *(Territory *const *)right;
    long long score_a = territory_attainment(a);
    long long score_b = territory_attainment(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->revenue != b->revenue) {
        return a->revenue > b->revenue ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_query(Store *store, char args[][MAX_WORD], int argc, int *count) {
    if (argc != 1) {
        return ERR_SYNTAX;
    }
    long long limit = 0;
    if (!parse_int(args[0], 0, 1000, &limit)) {
        return ERR_ARG;
    }
    Territory *ordered[MAX_TERRITORIES];
    int size = 0;
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        if (store->items[i].live) {
            ordered[size] = &store->items[i];
            size += 1;
        }
    }
    qsort(ordered, (size_t)size, sizeof(Territory *), rank_order);
    int take = (int)limit;
    if (take > size) {
        take = size;
    }
    for (int i = 0; i < take; i += 1) {
        Territory *territory = ordered[i];
        printf("RANK %d %s %s %lld %lld\n", i + 1, territory->id,
               territory->rep, territory_attainment(territory),
               territory->revenue);
    }
    *count = take;
    return ERR_NONE;
}
