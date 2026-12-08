#include "common.h"

static int find_index(const Registry *registry, const char *ident)
{
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

bool reg_add(Registry *registry, const Timer *timer)
{
    int index;
    if (registry->count >= MAX_TIMERS || find_index(registry, timer->ident) >= 0) {
        return false;
    }
    index = registry->count;
    while (index > 0 &&
           strcmp(registry->items[index - 1].ident, timer->ident) > 0) {
        registry->items[index] = registry->items[index - 1];
        index -= 1;
    }
    registry->items[index] = *timer;
    registry->count += 1;
    return true;
}

Timer *reg_get(Registry *registry, const char *ident)
{
    int index = find_index(registry, ident);
    return index < 0 ? NULL : &registry->items[index];
}

void reg_restore(Registry *registry, const char *ident, bool present,
                 const Timer *before)
{
    int index = find_index(registry, ident);
    if (!present) {
        if (index >= 0) {
            memmove(&registry->items[index], &registry->items[index + 1],
                    (size_t)(registry->count - index - 1) * sizeof(Timer));
            registry->count -= 1;
        }
        return;
    }
    if (index >= 0) {
        registry->items[index] = *before;
        return;
    }
    index = 0;
    while (index < registry->count &&
           strcmp(registry->items[index].ident, before->ident) < 0) {
        index += 1;
    }
    if (registry->count >= MAX_TIMERS) {
        return;
    }
    memmove(&registry->items[index + 1], &registry->items[index],
            (size_t)(registry->count - index) * sizeof(Timer));
    registry->items[index] = *before;
    registry->count += 1;
}

int reg_copy(const Registry *registry, Timer *out, int cap)
{
    int count = registry->count < cap ? registry->count : cap;
    memcpy(out, registry->items, (size_t)count * sizeof(Timer));
    return count;
}

int reg_size(const Registry *registry)
{
    return registry->count;
}
