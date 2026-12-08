#include "common.h"

void reg_init(Registry *registry)
{
    registry->count = 0;
}

StatusCode reg_add(Registry *registry, const Record *record)
{
    if (reg_find(registry, record->id) != NULL || registry->count >= MAX_RECORDS) {
        return ST_DUPLICATE;
    }
    registry->items[registry->count] = *record;
    ++registry->count;
    return ST_OK;
}

Record *reg_find(Registry *registry, const char *id)
{
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id)
{
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            size_t remaining = registry->count - index - 1;
            if (remaining > 0) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        remaining * sizeof(Record));
            }
            --registry->count;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry)
{
    return registry->count;
}

void reg_snapshot(const Registry *registry, Registry *snapshot)
{
    *snapshot = *registry;
}

void reg_restore(Registry *registry, const Registry *snapshot)
{
    *registry = *snapshot;
}
