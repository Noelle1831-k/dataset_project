#include "common.h"

static const char *const DOM_MODES[3] = {"bus", "train", "taxi"};

void dom_copy(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (i + 1 < cap && src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

int dom_mode_index(const char *mode) {
    int i;
    for (i = 0; i < 3; i++) {
        if (strcmp(DOM_MODES[i], mode) == 0) {
            return i;
        }
    }
    return -1;
}

const char *dom_mode_name(int idx) {
    if (idx < 0 || idx > 2) {
        return "unknown";
    }
    return DOM_MODES[idx];
}

const char *dom_status_of(const Vehicle *vehicle) {
    if (vehicle->passengers >= vehicle->capacity) {
        return "FULL";
    }
    if (vehicle->delay_sec > DELAY_ALERT_SEC) {
        return "DELAYED";
    }
    if (vehicle->passengers == 0) {
        return "IDLE";
    }
    return "ACTIVE";
}

int64_t dom_load_penalty(const Vehicle *vehicle) {
    if (vehicle->capacity <= 0) {
        return DELAY_PENALTY_CAP;
    }
    int64_t scaled = (vehicle->passengers * SCORE_BASE) / vehicle->capacity;
    return scaled / LOAD_DIVISOR;
}

int64_t dom_delay_penalty(const Vehicle *vehicle) {
    if (vehicle->delay_sec <= 0) {
        return 0;
    }
    int64_t raw = vehicle->delay_sec * DELAY_FACTOR;
    return raw < DELAY_PENALTY_CAP ? raw : DELAY_PENALTY_CAP;
}

int64_t dom_score_of(const Vehicle *vehicle) {
    int64_t total = SCORE_BASE - dom_load_penalty(vehicle) - dom_delay_penalty(vehicle);
    return total < 0 ? 0 : total;
}

Vehicle dom_make_vehicle(const char *vid, const char *mode, const char *route,
                         int64_t capacity) {
    Vehicle vehicle;
    memset(&vehicle, 0, sizeof(vehicle));
    dom_copy(vehicle.vid, ID_MAX, vid);
    dom_copy(vehicle.mode, MODE_MAX, mode);
    dom_copy(vehicle.route, ROUTE_MAX, route);
    vehicle.capacity = capacity;
    vehicle.stop_index = 0;
    vehicle.delay_sec = 0;
    vehicle.passengers = 0;
    return vehicle;
}

int dom_passengers_fit(const Vehicle *vehicle, int64_t passengers) {
    return passengers >= 0 && passengers <= vehicle->capacity;
}
