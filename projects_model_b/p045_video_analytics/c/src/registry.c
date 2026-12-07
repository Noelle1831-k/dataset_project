#include "common.h"

static int compare_ids(const void *left, const void *right)
{
    const Feed *first = *(const Feed *const *)left;
    const Feed *second = *(const Feed *const *)right;
    return strcmp(first->id, second->id);
}

void reg_reset(Registry *registry)
{
    registry->n = 0;
}

Feed *reg_find(Registry *registry, const char *cam)
{
    int index;
    for (index = 0; index < registry->n; index += 1) {
        if (strcmp(registry->items[index].id, cam) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_insert(Registry *registry, const Feed *feed)
{
    if (registry->n >= MAX_FEEDS || reg_find(registry, feed->id) != NULL) {
        return false;
    }
    registry->items[registry->n] = *feed;
    registry->n += 1;
    return true;
}

bool reg_drop(Registry *registry, const char *cam)
{
    int index;
    for (index = 0; index < registry->n; index += 1) {
        if (strcmp(registry->items[index].id, cam) == 0) {
            int shift;
            for (shift = index; shift + 1 < registry->n; shift += 1) {
                registry->items[shift] = registry->items[shift + 1];
            }
            registry->n -= 1;
            return true;
        }
    }
    return false;
}

int reg_size(const Registry *registry)
{
    return registry->n;
}

int reg_ordered(const Registry *registry, const Feed **rows, int cap)
{
    int count = registry->n < cap ? registry->n : cap;
    int index;
    for (index = 0; index < count; index += 1) {
        rows[index] = &registry->items[index];
    }
    qsort((void *)rows, (size_t)count, sizeof(rows[0]), compare_ids);
    return count;
}
