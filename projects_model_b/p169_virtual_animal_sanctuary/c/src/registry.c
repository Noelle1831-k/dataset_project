#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

int reg_find(const Registry *registry, const char *ident)
{
    int index;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->animals[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

bool reg_add(Registry *registry, const Animal *animal)
{
    int slot;
    if (registry->count >= MAX_ANIMALS) {
        return false;
    }
    if (reg_find(registry, animal->ident) >= 0) {
        return false;
    }
    slot = dom_habitat_index(animal->habitat);
    registry->animals[registry->count] = *animal;
    registry->count += 1;
    registry->active += 1;
    if (slot >= 0) {
        registry->occupancy[slot] += 1;
    }
    return true;
}

bool reg_mark_released(Registry *registry, int index)
{
    int slot;
    if (index < 0 || index >= registry->count) {
        return false;
    }
    if (registry->animals[index].status != STATUS_ACTIVE) {
        return false;
    }
    slot = dom_habitat_index(registry->animals[index].habitat);
    registry->animals[index].status = STATUS_RELEASED;
    registry->active -= 1;
    registry->released += 1;
    if (slot >= 0) {
        registry->occupancy[slot] -= 1;
    }
    return true;
}

int64_t reg_occupancy(const Registry *registry, const char *habitat)
{
    int slot = dom_habitat_index(habitat);
    if (slot < 0) {
        return 0;
    }
    return registry->occupancy[slot];
}

void reg_snapshot(const Registry *registry, Snapshot *snap)
{
    snap->count = registry->count;
    memcpy(snap->animals, registry->animals,
           sizeof(Animal) * (size_t)registry->count);
    snap->active = registry->active;
    snap->released = registry->released;
    memcpy(snap->occupancy, registry->occupancy, sizeof(registry->occupancy));
}

void reg_restore(Registry *registry, const Snapshot *snap)
{
    registry->count = snap->count;
    memcpy(registry->animals, snap->animals,
           sizeof(Animal) * (size_t)snap->count);
    registry->active = snap->active;
    registry->released = snap->released;
    memcpy(registry->occupancy, snap->occupancy, sizeof(registry->occupancy));
}

int64_t reg_size(const Registry *registry)
{
    return (int64_t)registry->count;
}
