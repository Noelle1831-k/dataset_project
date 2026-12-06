#include "app.h"

static long long score_of(const Entity *entity) {
    return (long long)entity->rarity * 100 + entity->count;
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Entity *left = *(const Entity * const *)left_ptr;
    const Entity *right = *(const Entity * const *)right_ptr;
    long long left_score = score_of(left);
    long long right_score = score_of(right);
    if (left_score != right_score) {
        if (left_score > right_score) {
            return -1;
        }
        return 1;
    }
    int names = strcmp(left->name, right->name);
    if (names != 0) {
        return names;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

void cmd_rank(const Store *store, Token *args, int argc) {
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    long long limit = 0;
    if (!parse_integer(args[0], &limit)) {
        printf("ERR ARG\n");
        return;
    }
    if (limit < 1 || limit > 10000) {
        printf("ERR DOMAIN\n");
        return;
    }
    const char *habitat = args[1];
    if (strcmp(habitat, "ALL") != 0 && !is_habitat(habitat)) {
        printf("ERR DOMAIN\n");
        return;
    }
    const Entity *pool[MAX_ITEMS];
    int pool_size = 0;
    for (int i = 0; i < store->size; i += 1) {
        const Entity *entity = &store->items[i];
        if (strcmp(habitat, "ALL") == 0 ||
            strcmp(entity->habitat, habitat) == 0) {
            pool[pool_size] = entity;
            pool_size += 1;
        }
    }
    qsort(pool, (size_t)pool_size, sizeof(Entity *), compare_rank);
    int emitted = pool_size;
    if (limit < emitted) {
        emitted = (int)limit;
    }
    for (int pos = 0; pos < emitted; pos += 1) {
        const Entity *entity = pool[pos];
        printf("%d|%d|%s|%s|%d|%d|%s|%lld\n", pos + 1, entity->id,
               entity->kind, entity->habitat, entity->rarity, entity->count,
               entity->name, score_of(entity));
    }
    printf("END %d\n", emitted);
}
