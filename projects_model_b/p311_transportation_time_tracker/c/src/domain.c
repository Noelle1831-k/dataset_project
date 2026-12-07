#include "common.h"

const char *const dom_modes[5] = {"walk", "bike", "car", "bus", "train"};
const int dom_mode_count = 5;
const char *const dom_statuses[3] = {"planned", "active", "done"};
const int dom_status_count = 3;

static int64_t mode_speed(const char *mode) {
    if (strcmp(mode, "walk") == 0) {
        return 5000;
    }
    if (strcmp(mode, "bike") == 0) {
        return 15000;
    }
    if (strcmp(mode, "car") == 0) {
        return 30000;
    }
    if (strcmp(mode, "bus") == 0) {
        return 20000;
    }
    return 60000;
}

static bool uses_traffic(const char *mode) {
    return strcmp(mode, "car") == 0 || strcmp(mode, "bus") == 0;
}

int64_t dom_compute_estimate(const char *mode, int64_t distance_m,
                             int64_t base_min, int64_t traffic_bps,
                             int64_t wait_min) {
    int64_t speed = mode_speed(mode);
    int64_t travel = (distance_m * 60 + speed - 1) / speed;
    int64_t factor = uses_traffic(mode) ? traffic_bps : 0;
    int64_t adjusted = (travel * (10000 + factor) + 9999) / 10000;
    return base_min + wait_min + adjusted;
}

Trip dom_create_trip(const char *tid, const char *mode, int64_t distance_m,
                     int64_t base_min, int64_t traffic_bps, int64_t wait_min) {
    Trip trip;
    memset(&trip, 0, sizeof(trip));
    snprintf(trip.tid, sizeof(trip.tid), "%s", tid);
    snprintf(trip.mode, sizeof(trip.mode), "%s", mode);
    trip.distance_m = distance_m;
    trip.base_min = base_min;
    trip.traffic_bps = traffic_bps;
    trip.wait_min = wait_min;
    trip.status = 0;
    trip.actual_min = -1;
    trip.estimate_min = dom_compute_estimate(mode, distance_m, base_min, traffic_bps, wait_min);
    return trip;
}

void dom_refresh_estimate(Trip *trip) {
    trip->estimate_min = dom_compute_estimate(trip->mode, trip->distance_m,
        trip->base_min, trip->traffic_bps, trip->wait_min);
}

const char *dom_status_name(int status) {
    if (status == 1) {
        return "active";
    }
    if (status == 2) {
        return "done";
    }
    return "planned";
}

bool dom_is_late(const Trip *trip) {
    return trip->status == 2 && trip->actual_min > trip->estimate_min;
}

int64_t dom_late_minutes(const Trip *trip) {
    return dom_is_late(trip) ? trip->actual_min - trip->estimate_min : 0;
}
