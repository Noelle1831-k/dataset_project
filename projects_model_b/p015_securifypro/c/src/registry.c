#include "common.h"

static int reg_find_index(const Registry *registry, const char *asset_id)
{
    int index;
    for (index = 0; index < MAX_ASSETS; index += 1) {
        if (registry->slots[index].active &&
            strcmp(registry->slots[index].asset.asset_id, asset_id) == 0) {
            return index;
        }
    }
    return -1;
}

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

int reg_put(Registry *registry, const Asset *asset)
{
    int index = reg_find_index(registry, asset->asset_id);
    if (index >= 0) {
        registry->slots[index].asset = *asset;
        return 0;
    }
    for (index = 0; index < MAX_ASSETS; index += 1) {
        if (!registry->slots[index].active) {
            registry->slots[index].active = 1;
            registry->slots[index].asset = *asset;
            registry->count += 1;
            return 1;
        }
    }
    return -1;
}

const Asset *reg_get(const Registry *registry, const char *asset_id)
{
    int index = reg_find_index(registry, asset_id);
    return index < 0 ? NULL : &registry->slots[index].asset;
}

bool reg_contains(const Registry *registry, const char *asset_id)
{
    return reg_find_index(registry, asset_id) >= 0;
}

bool reg_remove(Registry *registry, const char *asset_id)
{
    int index = reg_find_index(registry, asset_id);
    if (index < 0) {
        return false;
    }
    registry->slots[index].active = 0;
    registry->count -= 1;
    return true;
}

int reg_count(const Registry *registry)
{
    return registry->count;
}

int reg_alert_count(const Registry *registry)
{
    int index;
    int total = 0;
    for (index = 0; index < MAX_ASSETS; index += 1) {
        char status[STATUS_MAX];
        if (!registry->slots[index].active) {
            continue;
        }
        dom_status_of(&registry->slots[index].asset, status);
        if (strcmp(status, "ALERT") == 0) {
            total += 1;
        }
    }
    return total;
}

void reg_state_counts(const Registry *registry, int *safe, int *watch, int *alert)
{
    int index;
    *safe = 0;
    *watch = 0;
    *alert = 0;
    for (index = 0; index < MAX_ASSETS; index += 1) {
        char status[STATUS_MAX];
        if (!registry->slots[index].active) {
            continue;
        }
        dom_status_of(&registry->slots[index].asset, status);
        if (strcmp(status, "SAFE") == 0) {
            *safe += 1;
        } else if (strcmp(status, "WATCH") == 0) {
            *watch += 1;
        } else {
            *alert += 1;
        }
    }
}
