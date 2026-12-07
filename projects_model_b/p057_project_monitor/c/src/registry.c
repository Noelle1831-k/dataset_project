#include "common.h"

int reg_find(const Registry *registry, const char *ident) {
    int index = 0;
    while (index < registry->count) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return index;
        }
        index++;
    }
    return -1;
}

Project *reg_get(Registry *registry, const char *ident) {
    int index = reg_find(registry, ident);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

bool reg_add(Registry *registry, const Project *project, const char **err) {
    if (reg_find(registry, project->ident) >= 0) {
        *err = "EXISTS";
        return false;
    }
    if (registry->count >= REG_MAX) {
        *err = "FULL";
        return false;
    }
    registry->items[registry->count] = *project;
    registry->count++;
    return true;
}

bool reg_restore(Registry *registry, const Project *project, const char **err) {
    int index = reg_find(registry, project->ident);
    if (index >= 0) {
        registry->items[index] = *project;
        return true;
    }
    return reg_add(registry, project, err);
}

bool reg_remove(Registry *registry, const char *ident, Project *out,
                const char **err) {
    int index = reg_find(registry, ident);
    if (index < 0) {
        *err = "NOT_FOUND";
        return false;
    }
    *out = registry->items[index];
    registry->items[index] = registry->items[registry->count - 1];
    registry->count--;
    return true;
}
