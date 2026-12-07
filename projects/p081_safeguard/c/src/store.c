#include "app.h"

void store_init(State *state) {
    state->count = 0;
}

int store_status_for(int risk, int trust) {
    if (risk >= 700 || trust <= 150) {
        return 1;
    }
    return 0;
}

void store_refresh(Device *device) {
    device->status = store_status_for(device->risk, device->trust);
}

void store_make(Device *device, const char *id, int trust) {
    snprintf(device->id, sizeof(device->id), "%s", id);
    device->trust = trust;
    device->risk = 0;
    device->status = store_status_for(0, trust);
    device->scans = 0;
    device->last_sev = 0;
}

Device *store_find(State *state, const char *id) {
    for (int i = 0; i < state->count; i += 1) {
        if (strcmp(state->items[i].id, id) == 0) {
            return &state->items[i];
        }
    }
    return NULL;
}

int store_count(const State *state) {
    return state->count;
}

void store_snapshot(State *destination, const State *source) {
    *destination = *source;
}

void store_restore(State *destination, const State *source) {
    *destination = *source;
}

void store_format(const Device *device, char *out, size_t capacity) {
    snprintf(out, capacity, "DEV %s %d %d %d %d %d", device->id,
             device->trust, device->risk, device->status, device->scans,
             device->last_sev);
}
