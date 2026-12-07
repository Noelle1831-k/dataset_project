#include "common.h"

static size_t find_index(const Registry *registry, const char *rid) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].rid, rid) == 0) {
            return index;
        }
    }
    return registry->count;
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->items);
    free(registry->order);
    reg_init(registry);
}

bool reg_has(const Registry *registry, const char *rid) {
    return find_index(registry, rid) < registry->count;
}

const Route *reg_get(const Registry *registry, const char *rid) {
    size_t index = find_index(registry, rid);
    return index == registry->count ? NULL : &registry->items[index];
}

int reg_put(Registry *registry, const Route *route) {
    size_t index = find_index(registry, route->rid);
    if (index < registry->count) {
        registry->items[index] = *route;
        return 0;
    }
    if (registry->count == registry->capacity) {
        size_t next = registry->capacity == 0 ? 16 : registry->capacity * 2;
        Route *grown = (Route *)realloc(registry->items, next * sizeof(Route));
        if (grown == NULL) {
            return cli_fail("INTERNAL");
        }
        registry->items = grown;
        registry->capacity = next;
    }
    if (registry->order_count == registry->order_capacity) {
        size_t next = registry->order_capacity == 0 ? 16 : registry->order_capacity * 2;
        char (*grown)[ROUTE_ID_MAX + 1] = realloc(
            registry->order, next * sizeof(*registry->order));
        if (grown == NULL) {
            return cli_fail("INTERNAL");
        }
        registry->order = grown;
        registry->order_capacity = next;
    }
    registry->items[registry->count++] = *route;
    strncpy(registry->order[registry->order_count], route->rid, ROUTE_ID_MAX);
    registry->order[registry->order_count][ROUTE_ID_MAX] = '\0';
    registry->order_count++;
    return 0;
}

bool reg_remove(Registry *registry, const char *rid) {
    size_t index = find_index(registry, rid);
    if (index == registry->count) {
        return false;
    }
    for (size_t move = index + 1; move < registry->count; ++move) {
        registry->items[move - 1] = registry->items[move];
    }
    registry->count--;
    for (size_t order = 0; order < registry->order_count; ++order) {
        if (strcmp(registry->order[order], rid) == 0) {
            for (size_t move = order + 1; move < registry->order_count; ++move) {
                strcpy(registry->order[move - 1], registry->order[move]);
            }
            registry->order_count--;
            break;
        }
    }
    return true;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

Route *reg_snapshot(const Registry *registry, size_t *count) {
    *count = registry->order_count;
    if (registry->order_count == 0) {
        return NULL;
    }
    Route *snapshot = (Route *)malloc(registry->order_count * sizeof(Route));
    if (snapshot == NULL) {
        cli_fail("INTERNAL");
        return NULL;
    }
    for (size_t index = 0; index < registry->order_count; ++index) {
        const Route *found = reg_get(registry, registry->order[index]);
        if (found == NULL) {
            free(snapshot);
            cli_fail("INTERNAL");
            return NULL;
        }
        snapshot[index] = *found;
    }
    return snapshot;
}
