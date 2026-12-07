#include "common.h"
void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}
int reg_find(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return i;
    }
    return -1;
}
int reg_add(Registry *registry, const Route *route) {
    if (reg_find(registry, route->id) >= 0) return ST_EXISTS;
    if (registry->count >= MAX_ROUTES) return ST_RANGE;
    registry->items[registry->count++] = *route;
    registry->added += 1;
    return ST_OK;
}
Route *reg_get(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    return index < 0 ? NULL : &registry->items[index];
}
int reg_replace(Registry *registry, const Route *route) {
    int index = reg_find(registry, route->id);
    if (index < 0) return ST_NOT_FOUND;
    registry->items[index] = *route;
    return ST_OK;
}
int reg_remove(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    if (index < 0) return ST_NOT_FOUND;
    for (int i = index; i + 1 < registry->count; ++i) registry->items[i] = registry->items[i + 1];
    registry->count -= 1;
    registry->removed += 1;
    return ST_OK;
}
void reg_snapshot(const Registry *source, Registry *target) {
    memcpy(target, source, sizeof(*target));
}
int reg_mode_count(const Registry *registry, const char *mode) {
    int count = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].mode, mode) == 0) ++count;
    }
    return count;
}
