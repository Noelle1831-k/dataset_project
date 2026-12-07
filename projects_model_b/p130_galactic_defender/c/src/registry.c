#include "common.h"

void reg_reset(Registry *registry, const char *galaxy) {
    registry->initialized = true;
    strncpy(registry->galaxy, galaxy, MAX_ID);
    registry->galaxy[MAX_ID] = '\0';
    registry->pilot_count = 0;
    registry->sector_count = 0;
}

void reg_add_pilot(Registry *registry, const Pilot *pilot) {
    if (registry->pilot_count >= MAX_PILOTS) return;
    registry->pilots[registry->pilot_count] = *pilot;
    registry->pilot_count += 1;
}

void reg_add_sector(Registry *registry, const Sector *sector) {
    if (registry->sector_count >= MAX_SECTORS) return;
    registry->sectors[registry->sector_count] = *sector;
    registry->sector_count += 1;
}

Pilot *reg_find_pilot(Registry *registry, const char *ident) {
    for (int i = 0; i < registry->pilot_count; ++i) {
        if (strcmp(registry->pilots[i].ident, ident) == 0) {
            return &registry->pilots[i];
        }
    }
    return NULL;
}

Sector *reg_find_sector(Registry *registry, const char *ident) {
    for (int i = 0; i < registry->sector_count; ++i) {
        if (strcmp(registry->sectors[i].ident, ident) == 0) {
            return &registry->sectors[i];
        }
    }
    return NULL;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}
