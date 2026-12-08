#include "common.h"

static int compare_units(const void *left, const void *right) {
    const Unit *a = (const Unit *)left;
    const Unit *b = (const Unit *)right;
    return strcmp(a->callsign, b->callsign);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    for (int i = 0; i < 3; ++i) {
        registry->zones[i] = dom_zone_initial();
    }
}

bool reg_add(Registry *registry, const Unit *unit) {
    if (reg_size(registry) >= MAX_UNITS) {
        return false;
    }
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->units[i].callsign, unit->callsign) == 0) {
            return false;
        }
    }
    registry->units[registry->count] = *unit;
    registry->count += 1;
    return true;
}

Unit *reg_get(Registry *registry, const char *callsign) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->units[i].callsign, callsign) == 0) {
            return &registry->units[i];
        }
    }
    return NULL;
}

int reg_size(const Registry *registry) {
    return registry->count;
}

int reg_active_count(const Registry *registry) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (registry->units[i].status == UNIT_ACTIVE) {
            total += 1;
        }
    }
    return total;
}

int reg_all_units(const Registry *registry, Unit *out, int capacity) {
    int count = registry->count;
    if (count > capacity) {
        count = capacity;
    }
    memcpy(out, registry->units, (size_t)count * sizeof(Unit));
    qsort(out, (size_t)count, sizeof(Unit), compare_units);
    return count;
}

int reg_team_units(const Registry *registry, Team team, Unit *out,
                   int capacity) {
    Unit roster[MAX_UNITS];
    int total = reg_all_units(registry, roster, MAX_UNITS);
    int count = 0;
    for (int i = 0; i < total && count < capacity; ++i) {
        if (roster[i].team == team) {
            out[count] = roster[i];
            count += 1;
        }
    }
    return count;
}

void reg_export(const Registry *registry, Snapshot *snapshot) {
    snapshot->tick = registry->tick;
    snapshot->unit_count = registry->count;
    memcpy(snapshot->units, registry->units,
           (size_t)registry->count * sizeof(Unit));
    memcpy(snapshot->zones, registry->zones, sizeof(registry->zones));
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->tick = snapshot->tick;
    registry->count = snapshot->unit_count;
    memcpy(registry->units, snapshot->units,
           (size_t)snapshot->unit_count * sizeof(Unit));
    memcpy(registry->zones, snapshot->zones, sizeof(registry->zones));
}

Zone *reg_zone(Registry *registry, const char *name) {
    for (int i = 0; i < 3; ++i) {
        const char *zone_name = i == 0 ? "ALPHA"
            : (i == 1 ? "BRAVO" : "CHARLIE");
        if (strcmp(name, zone_name) == 0) {
            return &registry->zones[i];
        }
    }
    return NULL;
}

void reg_bump_tick(Registry *registry) {
    registry->tick += 1;
}
