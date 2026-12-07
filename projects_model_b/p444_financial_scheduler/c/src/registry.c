#include "common.h"

void reg_init(Registry *registry)
{
    registry->count = 0;
}

int reg_count(const Registry *registry)
{
    return registry->count;
}

const Entry *reg_find(const Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Entry *entry)
{
    if (reg_find(registry, entry->id) != NULL) {
        return ST_DUP;
    }
    if (registry->count >= REG_MAX_ENTRIES) {
        return ST_RANGE;
    }
    registry->items[registry->count] = *entry;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Entry *entry)
{
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, entry->id) == 0) {
            registry->items[index] = *entry;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

bool reg_remove(Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            int shift;
            for (shift = index; shift + 1 < registry->count; shift += 1) {
                registry->items[shift] = registry->items[shift + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_snapshot(const Registry *registry, Registry *out)
{
    *out = *registry;
}

void reg_restore(Registry *registry, const Registry *snapshot)
{
    *registry = *snapshot;
}
