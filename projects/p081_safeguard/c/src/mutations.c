#include "app.h"

static Outcome result_error(const char *message) {
    Outcome result;
    result.ok = false;
    snprintf(result.line, sizeof(result.line), "%s", message);
    return result;
}

Outcome mutations_create(State *state, const char *id, int trust) {
    Outcome result;
    if (store_count(state) >= MAX_DEVICES) {
        return result_error("ERR LIMIT");
    }
    if (store_find(state, id) != NULL) {
        return result_error("ERR EXISTS");
    }
    store_make(&state->items[state->count], id, trust);
    state->count += 1;
    result.ok = true;
    snprintf(result.line, sizeof(result.line), "OK DEVICE %s %d", id, trust);
    return result;
}

Outcome mutations_scan(State *state, const char *id, int severity, int duration) {
    Outcome result;
    Device *device = store_find(state, id);
    if (device == NULL) {
        return result_error("ERR NOTFOUND");
    }
    int gain = severity * 2 + duration / 50;
    if (device->risk + gain > 1000) {
        device->risk = 1000;
    } else {
        device->risk += gain;
    }
    int loss = severity / 3;
    if (device->trust - loss < 0) {
        device->trust = 0;
    } else {
        device->trust -= loss;
    }
    device->scans += 1;
    device->last_sev = severity;
    store_refresh(device);
    result.ok = true;
    snprintf(result.line, sizeof(result.line), "OK SCAN %s %d %d %d %d",
             id, device->trust, device->risk, device->status, device->scans);
    return result;
}

Outcome mutations_patch(State *state, const char *id, int delta) {
    Outcome result;
    Device *device = store_find(state, id);
    if (device == NULL) {
        return result_error("ERR NOTFOUND");
    }
    int adjusted = device->trust + delta;
    if (adjusted > 1000) {
        adjusted = 1000;
    } else if (adjusted < 0) {
        adjusted = 0;
    }
    device->trust = adjusted;
    store_refresh(device);
    result.ok = true;
    snprintf(result.line, sizeof(result.line), "OK PATCH %s %d %d %d", id,
             device->trust, device->risk, device->status);
    return result;
}
