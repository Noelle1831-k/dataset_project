#include "common.h"

void reg_init(Registry *registry)
{
    registry->size = 0;
    registry->registered = 0;
    registry->removed = 0;
}

int reg_count(const Registry *registry)
{
    return registry->size;
}

Quest *reg_items(Registry *registry)
{
    return registry->items;
}

int reg_find(const Registry *registry, const char *id)
{
    for (int i = 0; i < registry->size; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const Quest *quest)
{
    if (reg_find(registry, quest->id) >= 0) {
        return ST_DUPLICATE;
    }
    if (registry->size >= MAX_QUESTS) {
        return ST_BAD_ARG;
    }
    registry->items[registry->size++] = *quest;
    registry->registered += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Quest *quest)
{
    int index = reg_find(registry, quest->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    registry->items[index] = *quest;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, int index, Quest *removed)
{
    if (index < 0 || index >= registry->size) {
        return ST_NOT_FOUND;
    }
    *removed = registry->items[index];
    for (int i = index; i + 1 < registry->size; ++i) {
        registry->items[i] = registry->items[i + 1];
    }
    registry->size -= 1;
    registry->removed += 1;
    return ST_OK;
}

StatusCode reg_restore(Registry *registry, const Quest *quest)
{
    int index = reg_find(registry, quest->id);
    if (index >= 0) {
        registry->items[index] = *quest;
        return ST_OK;
    }
    if (registry->size >= MAX_QUESTS) {
        return ST_BAD_ARG;
    }
    registry->items[registry->size++] = *quest;
    return ST_OK;
}
