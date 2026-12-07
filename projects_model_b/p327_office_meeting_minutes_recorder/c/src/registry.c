#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

Record *reg_find(Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            return &registry->rows[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode reg_put(Registry *registry, const Record *record)
{
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->rows[index].id, record->id) == 0) {
            registry->rows[index] = *record;
            return ST_OK;
        }
    }
    if (registry->count >= MAX_RECORDS) {
        return ST_RANGE;
    }
    registry->rows[registry->count] = *record;
    registry->count += 1;
    registry->registrations += 1;
    return ST_OK;
}

bool reg_erase(Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            for (int move = index; move + 1 < registry->count; ++move) {
                registry->rows[move] = registry->rows[move + 1];
            }
            registry->count -= 1;
            registry->removals += 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry)
{
    return registry->count;
}
