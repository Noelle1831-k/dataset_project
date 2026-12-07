#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

int reg_size(const Registry *registry) {
    return registry->count;
}

Threat *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Threat *record) {
    if (reg_get(registry, record->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (registry->count >= TH_REG_CAP) {
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *record;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_put(Registry *registry, const Threat *record) {
    Threat *existing = reg_get(registry, record->id);
    if (existing != NULL) {
        *existing = *record;
        return ST_OK;
    }
    return reg_add(registry, record);
}

StatusCode reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            int tail = registry->count - index - 1;
            if (tail > 0) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (size_t)tail * sizeof(Threat));
            }
            registry->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_values(const Registry *registry, RecordList *out) {
    out->count = registry->count;
    if (registry->count > 0) {
        memcpy(out->items, registry->items, (size_t)registry->count * sizeof(Threat));
    }
    return ST_OK;
}
