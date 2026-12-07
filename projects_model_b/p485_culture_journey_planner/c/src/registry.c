#include "common.h"
int reg_find(const Registry *registry, const char *id)
{
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}
int reg_add(Registry *registry, const Site *site)
{
    if (registry->count >= MAX_SITES || reg_find(registry, site->id) >= 0) {
        return 0;
    }
    registry->items[registry->count] = *site;
    registry->count++;
    return 1;
}
int reg_remove(Registry *registry, const char *id)
{
    int index = reg_find(registry, id);
    int i;
    if (index < 0) {
        return 0;
    }
    for (i = index; i + 1 < registry->count; ++i) {
        registry->items[i] = registry->items[i + 1];
    }
    registry->count--;
    return 1;
}
void reg_restore(Registry *registry, const Snapshot *snapshot)
{
    registry->count = snapshot->count;
    if (snapshot->count > 0) {
        memcpy(registry->items, snapshot->items, sizeof(Site) * (size_t)snapshot->count);
    }
}
int reg_size(const Registry *registry)
{
    return registry->count;
}
void reg_snapshot(const Registry *registry, Snapshot *out)
{
    out->count = registry->count;
    out->items = NULL;
    if (registry->count > 0) {
        out->items = (Site *)malloc(sizeof(Site) * (size_t)registry->count);
        if (out->items != NULL) {
            memcpy(out->items, registry->items, sizeof(Site) * (size_t)registry->count);
        }
    }
}
