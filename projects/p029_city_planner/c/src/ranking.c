#include "app.h"

static int compare_pairs(const void *left, const void *right) {
    const Pair *a = (const Pair *)left;
    const Pair *b = (const Pair *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    if (a->item->id < b->item->id) {
        return -1;
    }
    if (a->item->id > b->item->id) {
        return 1;
    }
    return 0;
}

int do_rank(City *c, char **args, int argc) {
    int limit = 0;
    int type = -1;
    int i = 0;
    int total = 0;
    int *dist = NULL;
    Pair *pairs = NULL;
    if (argc < 1 || argc > 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_int_strict(args[0], &limit)) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (limit <= 0) {
        printf("ERR RANGE\n");
        return 0;
    }
    if (argc == 2) {
        type = parse_type(args[1]);
        if (type < 0) {
            printf("ERR TYPE\n");
            return 0;
        }
    }
    pairs = (Pair *)malloc(sizeof(Pair) * (size_t)(c->count > 0 ? c->count : 1));
    dist = road_distances(c);
    i = 0;
    while (i < c->count) {
        const Building *b = &c->buildings[i];
        if (type < 0 || b->type == type) {
            int d = building_distance(c, dist, b);
            int served = (d >= 0 && d <= SERVED_RANGE) ? 1 : 0;
            pairs[total].item = b;
            pairs[total].value = contribution(b, served);
            total = total + 1;
        }
        i = i + 1;
    }
    free(dist);
    qsort(pairs, (size_t)total, sizeof(Pair), compare_pairs);
    if (limit > total) {
        limit = total;
    }
    printf("RANK %d", limit);
    i = 0;
    while (i < limit) {
        printf("\n#%d %d %s VAL %lld", i + 1, pairs[i].item->id,
               TYPE_NAMES[pairs[i].item->type], pairs[i].value);
        i = i + 1;
    }
    printf("\n");
    free(pairs);
    return 1;
}
