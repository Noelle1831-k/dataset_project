#include "common.h"

void rv_init(RouteVec *vec) {
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
}

bool rv_push(RouteVec *vec, const Route *route) {
    if (vec->len == vec->cap) {
        size_t next_cap = vec->cap == 0 ? 8 : vec->cap * 2;
        Route *grown = realloc(vec->items, next_cap * sizeof(Route));
        if (grown == NULL) {
            return false;
        }
        vec->items = grown;
        vec->cap = next_cap;
    }
    vec->items[vec->len] = *route;
    vec->len += 1;
    return true;
}

void rv_free(RouteVec *vec) {
    free(vec->items);
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
    registry->adds = 0;
    registry->updates = 0;
    registry->removes = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

static bool reg_reserve(Registry *registry, size_t need) {
    if (need <= registry->cap) {
        return true;
    }
    size_t next_cap = registry->cap == 0 ? 8 : registry->cap;
    while (next_cap < need) {
        next_cap *= 2;
    }
    Route *grown = realloc(registry->items, next_cap * sizeof(Route));
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->cap = next_cap;
    return true;
}

bool reg_add(Registry *registry, const Route *route) {
    size_t pos = 0;
    while (pos < registry->len &&
           strcmp(registry->items[pos].id, route->id) < 0) {
        pos += 1;
    }
    if (pos < registry->len &&
        strcmp(registry->items[pos].id, route->id) == 0) {
        return false;
    }
    if (!reg_reserve(registry, registry->len + 1)) {
        return false;
    }
    memmove(registry->items + pos + 1, registry->items + pos,
            (registry->len - pos) * sizeof(Route));
    registry->items[pos] = *route;
    registry->len += 1;
    registry->adds += 1;
    return true;
}

bool reg_upsert(Registry *registry, const Route *route) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, route->id) == 0) {
            registry->items[index] = *route;
            return true;
        }
    }
    return reg_add(registry, route);
}

Route *reg_find(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Route *reg_find_const(const Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            memmove(registry->items + index, registry->items + index + 1,
                    (registry->len - index - 1) * sizeof(Route));
            registry->len -= 1;
            registry->removes += 1;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return registry->len;
}
