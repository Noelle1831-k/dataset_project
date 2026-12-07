#include "app.h"

static int compare_threat(const void *left, const void *right) {
    const Entity *a = *(Entity *const *)left;
    const Entity *b = *(Entity *const *)right;
    int ta = threat_of(a);
    int tb = threat_of(b);
    if (ta != tb) {
        return tb - ta;
    }
    return strcmp(a->ident, b->ident);
}

int order_entities(World *world, Entity **out, int capacity) {
    int count = alive_entities(world, out, capacity);
    qsort(out, (size_t)count, sizeof(Entity *), compare_threat);
    return count;
}

int rank(World *world, int k, char lines[][LINE_MAX_LEN], int capacity) {
    Entity *chosen[MAX_ENTITIES];
    int count = order_entities(world, chosen, MAX_ENTITIES);
    int limit = k;
    if (limit > count) {
        limit = count;
    }
    if (capacity < 1) {
        return 0;
    }
    snprintf(lines[0], LINE_MAX_LEN, "RANK %d", limit);
    int used = 1;
    for (int i = 0; i < limit && used < capacity; i += 1) {
        snprintf(lines[used], LINE_MAX_LEN, "R %d %s %d", i + 1, chosen[i]->ident,
                 threat_of(chosen[i]));
        used += 1;
    }
    return used;
}

Entity *top_entity(World *world) {
    Entity *chosen[MAX_ENTITIES];
    int count = order_entities(world, chosen, MAX_ENTITIES);
    if (count == 0) {
        return NULL;
    }
    return chosen[0];
}
