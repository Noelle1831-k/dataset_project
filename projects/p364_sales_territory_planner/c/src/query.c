#include "app.h"

static int list_order(const void *left, const void *right) {
    const Territory *a = *(Territory *const *)left;
    const Territory *b = *(Territory *const *)right;
    int by_region = strcmp(a->region, b->region);
    if (by_region != 0) {
        return by_region;
    }
    return strcmp(a->id, b->id);
}

int list_query(Store *store, char args[][MAX_WORD], int argc, int *count) {
    if (argc != 1) {
        return ERR_SYNTAX;
    }
    if (!is_identifier(args[0])) {
        return ERR_ARG;
    }
    Territory *selected[MAX_TERRITORIES];
    int size = 0;
    for (int i = 0; i < MAX_TERRITORIES; i += 1) {
        Territory *item = &store->items[i];
        if (!item->live) {
            continue;
        }
        if (strcmp(args[0], "ALL") == 0 || strcmp(item->region, args[0]) == 0) {
            selected[size] = item;
            size += 1;
        }
    }
    qsort(selected, (size_t)size, sizeof(Territory *), list_order);
    for (int i = 0; i < size; i += 1) {
        const Territory *territory = selected[i];
        printf("TERRITORY %s %s %s %s %s %lld %lld %lld %lld\n",
               territory->id, territory->region, territory->segment,
               territory->product, territory->rep, territory->quota,
               territory->revenue, territory->customers,
               territory_attainment(territory));
    }
    *count = size;
    return ERR_NONE;
}
