#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

void reg_clear(Registry *registry) {
    registry->count = 0;
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

StatusCode reg_add(Registry *registry, const Territory *territory) {
    if (registry->count >= MAX_TERRITORIES) {
        return ST_INTERNAL;
    }
    if (reg_find(registry, territory->id) >= 0) {
        return ST_DUPLICATE;
    }
    registry->items[registry->count] = *territory;
    registry->count += 1;
    return ST_OK;
}

Territory *reg_require(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

const Territory *reg_require_const(const Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

int reg_copy_items(const Registry *registry, Territory **out) {
    Territory *copy = NULL;
    if (registry->count > 0) {
        copy = (Territory *)malloc(sizeof(Territory) * (size_t)registry->count);
        if (copy == NULL) {
            return -1;
        }
        memcpy(copy, registry->items,
               sizeof(Territory) * (size_t)registry->count);
    }
    *out = copy;
    return registry->count;
}

void reg_restore(Registry *registry, const Territory *items, int count) {
    if (count > 0 && items != NULL) {
        memcpy(registry->items, items, sizeof(Territory) * (size_t)count);
    }
    registry->count = count;
}

int reg_owner_totals(const Registry *registry, OwnerTotal *out, int capacity) {
    int total_count = 0;
    for (int item = 0; item < registry->count; ++item) {
        const Territory *territory = &registry->items[item];
        int found = -1;
        for (int index = 0; index < total_count; ++index) {
            if (strcmp(out[index].owner, territory->owner) == 0) {
                found = index;
                break;
            }
        }
        if (found < 0) {
            if (total_count >= capacity) {
                break;
            }
            found = total_count;
            memset(&out[found], 0, sizeof(OwnerTotal));
            strcpy(out[found].owner, territory->owner);
            total_count += 1;
        }
        out[found].territories += 1;
        out[found].troops += territory->troops;
        out[found].income += territory->income;
        out[found].gold += territory->gold;
        out[found].defense += territory->defense;
        out[found].fort += territory->fort;
        out[found].develop += territory->develop;
    }
    return total_count;
}
