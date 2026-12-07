#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    registry->revision = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    reg_init(registry);
}

static StatusCode reg_grow(Registry *registry, const char **err) {
    if (registry->count < registry->capacity) {
        return ST_OK;
    }
    int next = registry->capacity == 0 ? 16 : registry->capacity * 2;
    Threat *items = (Threat *)realloc(registry->items, (size_t)next * sizeof(Threat));
    if (items == NULL) {
        *err = "SYNTAX";
        return ST_INTERNAL;
    }
    registry->items = items;
    registry->capacity = next;
    return ST_OK;
}

StatusCode reg_add(Registry *registry, const Threat *threat, const char **err) {
    if (reg_find(registry, threat->ident) != NULL) {
        *err = "DUPLICATE";
        return ST_DUPLICATE;
    }
    if (reg_grow(registry, err) != ST_OK) {
        return ST_INTERNAL;
    }
    registry->items[registry->count] = *threat;
    registry->count += 1;
    registry->revision += 1;
    return ST_OK;
}

const Threat *reg_find(const Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_replace(Registry *registry, const Threat *threat, const char **err) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, threat->ident) == 0) {
            registry->items[index] = *threat;
            registry->revision += 1;
            return ST_OK;
        }
    }
    *err = "NOT_FOUND";
    return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *registry, const char *ident, const char **err) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            for (int move = index; move + 1 < registry->count; move += 1) {
                registry->items[move] = registry->items[move + 1];
            }
            registry->count -= 1;
            registry->revision += 1;
            return ST_OK;
        }
    }
    *err = "NOT_FOUND";
    return ST_NOT_FOUND;
}

StatusCode reg_clone(const Registry *source, Registry *out, const char **err) {
    reg_init(out);
    if (source->count > 0) {
        out->items = (Threat *)malloc((size_t)source->count * sizeof(Threat));
        if (out->items == NULL) {
            *err = "SYNTAX";
            return ST_INTERNAL;
        }
        memcpy(out->items, source->items, (size_t)source->count * sizeof(Threat));
    }
    out->count = source->count;
    out->capacity = source->count;
    out->revision = source->revision;
    return ST_OK;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    if (snapshot->count > 0) {
        Threat *items = (Threat *)malloc((size_t)snapshot->count * sizeof(Threat));
        if (items == NULL) {
            return;
        }
        memcpy(items, snapshot->items, (size_t)snapshot->count * sizeof(Threat));
        free(registry->items);
        registry->items = items;
        registry->capacity = snapshot->count;
    } else {
        free(registry->items);
        registry->items = NULL;
        registry->capacity = 0;
    }
    registry->count = snapshot->count;
    registry->revision = snapshot->revision;
}

Aggregates reg_count(const Registry *registry) {
    Aggregates totals;
    memset(&totals, 0, sizeof(totals));
    totals.total = registry->count;
    for (int index = 0; index < registry->count; index += 1) {
        const Threat *threat = &registry->items[index];
        if (strcmp(threat->status, "OPEN") == 0) {
            totals.open += 1;
        } else if (strcmp(threat->status, "MITIGATED") == 0) {
            totals.mitigated += 1;
        } else if (strcmp(threat->status, "IGNORED") == 0) {
            totals.ignored += 1;
        }
        if (dom_alert(threat)) {
            totals.alerts += 1;
        }
    }
    return totals;
}
