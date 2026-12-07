#include "common.h"

static int compare_units(const void *left, const void *right)
{
    const Unit *a = (const Unit *)left;
    const Unit *b = (const Unit *)right;
    return strcmp(a->uid, b->uid);
}

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

void reg_clear(Registry *registry)
{
    registry->count = 0;
}

bool reg_add(Registry *registry, const Unit *unit)
{
    if (registry->count >= MAX_UNITS || reg_get_const(registry, unit->uid) != NULL) {
        return false;
    }
    registry->items[registry->count] = *unit;
    registry->count += 1;
    return true;
}

Unit *reg_get(Registry *registry, const char *uid)
{
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].uid, uid) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Unit *reg_get_const(const Registry *registry, const char *uid)
{
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].uid, uid) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_occupied(const Registry *registry, int64_t r, int64_t c,
                  const char *ignore)
{
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        const Unit *unit = &registry->items[index];
        if (strcmp(unit->uid, ignore) != 0 && unit->r == r && unit->c == c) {
            return true;
        }
    }
    return false;
}

size_t reg_ordered(const Registry *registry, Unit *out)
{
    size_t index;
    size_t count = registry->count;
    for (index = 0; index < count; ++index) {
        out[index] = registry->items[index];
    }
    qsort(out, count, sizeof(Unit), compare_units);
    return count;
}

size_t reg_snapshot(const Registry *registry, Unit *out)
{
    return reg_ordered(registry, out);
}

void reg_restore(Registry *registry, const Unit *units, size_t count)
{
    size_t index;
    size_t bounded = count > MAX_UNITS ? MAX_UNITS : count;
    for (index = 0; index < bounded; ++index) {
        registry->items[index] = units[index];
    }
    registry->count = bounded;
}

size_t reg_count(const Registry *registry)
{
    return registry->count;
}

size_t reg_team_count(const Registry *registry, const char *team)
{
    size_t index;
    size_t total = 0;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].team, team) == 0) {
            total += 1;
        }
    }
    return total;
}
