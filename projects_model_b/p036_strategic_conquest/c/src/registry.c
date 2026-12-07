#include "common.h"

static int compare_names(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_create_world(Registry *registry, int count) {
    memset(registry->provinces, 0, sizeof(registry->provinces));
    memset(registry->armies, 0, sizeof(registry->armies));
    registry->province_count = count;
    registry->army_count = 0;
    registry->turn = 0;
    registry->initialized = true;
    for (int index = 0; index < count; index++) {
        dom_build_province(index + 1, &registry->provinces[index]);
    }
}

Army *reg_add_army(Registry *registry, const char *aid, const char *owner, int64_t strength) {
    if (registry->army_count >= MAX_ARMIES) return NULL;
    Army *army = &registry->armies[registry->army_count++];
    memset(army, 0, sizeof(*army));
    snprintf(army->aid, sizeof(army->aid), "%s", aid);
    snprintf(army->owner, sizeof(army->owner), "%s", owner);
    snprintf(army->location, sizeof(army->location), "%s", "reserve");
    army->strength = strength;
    return army;
}

Province *reg_get_province(Registry *registry, const char *pid) {
    for (int i = 0; i < registry->province_count; i++) {
        if (strcmp(registry->provinces[i].pid, pid) == 0) return &registry->provinces[i];
    }
    return NULL;
}

Army *reg_get_army(Registry *registry, const char *aid) {
    for (int i = 0; i < registry->army_count; i++) {
        if (strcmp(registry->armies[i].aid, aid) == 0) return &registry->armies[i];
    }
    return NULL;
}

void reg_remove_army(Registry *registry, const char *aid) {
    for (int i = 0; i < registry->army_count; i++) {
        if (strcmp(registry->armies[i].aid, aid) == 0) {
            int moving = registry->army_count - i - 1;
            if (moving > 0) memmove(&registry->armies[i], &registry->armies[i + 1], (size_t)moving * sizeof(Army));
            registry->army_count--;
            return;
        }
    }
}

int reg_owner_names(const Registry *registry, char names[][MAX_ID], int max_names) {
    int count = 0;
    for (int i = 0; i < registry->province_count && count < max_names; i++) {
        const char *owner = registry->provinces[i].owner;
        if (strcmp(owner, "none") == 0) continue;
        bool seen = false;
        for (int j = 0; j < count; j++) if (strcmp(names[j], owner) == 0) seen = true;
        if (!seen) snprintf(names[count++], MAX_ID, "%s", owner);
    }
    for (int i = 0; i < registry->army_count && count < max_names; i++) {
        const char *owner = registry->armies[i].owner;
        bool seen = false;
        for (int j = 0; j < count; j++) if (strcmp(names[j], owner) == 0) seen = true;
        if (!seen) snprintf(names[count++], MAX_ID, "%s", owner);
    }
    qsort(names, (size_t)count, MAX_ID, compare_names);
    return count;
}

void reg_totals(const Registry *registry, int64_t *provinces, int64_t *armies, int64_t *garrison) {
    int64_t total = 0;
    for (int i = 0; i < registry->province_count; i++) total += registry->provinces[i].garrison;
    *provinces = registry->province_count;
    *armies = registry->army_count;
    *garrison = total;
}
