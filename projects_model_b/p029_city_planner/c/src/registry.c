#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Building *a = (const Building *)left;
    const Building *b = (const Building *)right;
    return strcmp(a->ident, b->ident);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->state.active = false;
}

void reg_reset(Registry *registry, int64_t budget) {
    dom_new_state(budget, &registry->state);
}

bool reg_active(const Registry *registry) {
    return registry->state.active;
}

void reg_snapshot(const Registry *registry, CityState *output) {
    *output = registry->state;
}

void reg_restore(Registry *registry, const CityState *snapshot) {
    registry->state = *snapshot;
}

const Building *reg_get(const Registry *registry, const char *ident) {
    for (int index = 0; index < registry->state.count; ++index) {
        if (strcmp(registry->state.items[index].ident, ident) == 0) {
            return &registry->state.items[index];
        }
    }
    return NULL;
}

Building *reg_get_mut(Registry *registry, const char *ident) {
    return (Building *)reg_get(registry, ident);
}

StatusCode reg_add(Registry *registry, const Building *building) {
    if (registry->state.count >= CITY_MAX_BUILDINGS) return ST_LIMIT;
    registry->state.items[registry->state.count] = *building;
    registry->state.count += 1;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->state.count; ++index) {
        if (strcmp(registry->state.items[index].ident, ident) == 0) {
            registry->state.items[index] =
                registry->state.items[registry->state.count - 1];
            registry->state.count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->state.count;
}

void reg_ordered(const Registry *registry, Building *output, int *count) {
    memcpy(output, registry->state.items,
           (size_t)registry->state.count * sizeof(Building));
    *count = registry->state.count;
    qsort(output, (size_t)*count, sizeof(Building), compare_ids);
}

Totals reg_totals(const Registry *registry) {
    Totals totals = {0, 0, 0, 0};
    for (int index = 0; index < registry->state.count; ++index) {
        const Building *building = &registry->state.items[index];
        totals.capacity += dom_capacity(building);
        totals.jobs += dom_jobs(building);
        totals.tax += dom_tax(building);
        totals.upkeep += dom_upkeep(building);
    }
    return totals;
}

KindCounts reg_kind_counts(const Registry *registry) {
    KindCounts counts = {{0, 0, 0}};
    for (int index = 0; index < registry->state.count; ++index) {
        counts.counts[(int)registry->state.items[index].kind] += 1;
    }
    return counts;
}
