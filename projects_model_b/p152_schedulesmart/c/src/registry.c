#include "common.h"

void reg_init(Registry *registry)
{
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry)
{
    free(registry->items);
    reg_init(registry);
}

bool reg_add(Registry *registry, const Task *task)
{
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, task->id) == 0) {
            return false;
        }
    }
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Task *grown = (Task *)realloc(registry->items, sizeof(Task) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count++] = *task;
    return true;
}

Task *reg_get(Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_replace(Registry *registry, const Task *task)
{
    Task *found = reg_get(registry, task->id);
    if (found == NULL) {
        return false;
    }
    *found = *task;
    return true;
}

bool reg_remove(Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            if (index + 1 < registry->count) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        sizeof(Task) * (size_t)(registry->count - index - 1));
            }
            --registry->count;
            return true;
        }
    }
    return false;
}

const Task *reg_items(const Registry *registry, int *count)
{
    *count = registry->count;
    return registry->items;
}

bool reg_restore(Registry *registry, const Task *tasks, int count)
{
    int index;
    reg_free(registry);
    for (index = 0; index < count; ++index) {
        if (!reg_add(registry, &tasks[index])) {
            return false;
        }
    }
    return true;
}
