#include "common.h"

static int compare_names(const void *left, const void *right) {
    const Team *const *a = (const Team *const *)left;
    const Team *const *b = (const Team *const *)right;
    return strcmp((*a)->name, (*b)->name);
}

void reg_init(Registry *registry) {
    registry->count = 0;
}

Team *reg_find(Registry *registry, const char *name) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->teams[index].name, name) == 0) {
            return &registry->teams[index];
        }
    }
    return NULL;
}

const Team *reg_find_const(const Registry *registry, const char *name) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->teams[index].name, name) == 0) {
            return &registry->teams[index];
        }
    }
    return NULL;
}

Team *reg_add(Registry *registry, const char *name, const char *league) {
    if (registry->count >= MAX_TEAMS) {
        return NULL;
    }
    Team *team = &registry->teams[registry->count];
    dom_make_team(team, name, league);
    registry->count += 1;
    return team;
}

bool reg_remove(Registry *registry, const char *name) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->teams[index].name, name) == 0) {
            int remaining = registry->count - index - 1;
            if (remaining > 0) {
                memmove(&registry->teams[index], &registry->teams[index + 1],
                        (size_t)remaining * sizeof(Team));
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_collect(const Registry *registry, const Team **out, int cap) {
    int count = registry->count < cap ? registry->count : cap;
    for (int index = 0; index < count; ++index) {
        out[index] = &registry->teams[index];
    }
    qsort((void *)out, (size_t)count, sizeof(out[0]), compare_names);
    return count;
}
