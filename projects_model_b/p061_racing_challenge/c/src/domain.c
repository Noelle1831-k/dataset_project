#include "common.h"

static int64_t vehicle_pace(const char *vehicle) {
    if (strcmp(vehicle, "bolt") == 0) {
        return 25;
    }
    if (strcmp(vehicle, "comet") == 0) {
        return 23;
    }
    return 21;
}

static int64_t track_modifier(const char *track) {
    if (strcmp(track, "city") == 0) {
        return 4;
    }
    if (strcmp(track, "desert") == 0) {
        return 0;
    }
    return -3;
}

StatusCode dom_make_racer(const char *id, const char *track, const char *vehicle,
                          int64_t skill, int64_t fuel, int64_t boost, Racer *out) {
    memset(out, 0, sizeof(*out));
    strncpy(out->id, id, ID_CAP - 1);
    strncpy(out->track, track, NAME_CAP - 1);
    strncpy(out->vehicle, vehicle, NAME_CAP - 1);
    out->skill = skill;
    out->fuel = fuel;
    out->boost = boost;
    out->progress = 0;
    strncpy(out->status, "active", STATUS_CAP - 1);
    out->elapsed = 0;
    out->finish_tick = 0;
    if (!dom_invariant(out)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

bool dom_invariant(const Racer *racer) {
    bool track_ok = strcmp(racer->track, "city") == 0 ||
                    strcmp(racer->track, "desert") == 0 ||
                    strcmp(racer->track, "alpine") == 0;
    bool vehicle_ok = strcmp(racer->vehicle, "bolt") == 0 ||
                      strcmp(racer->vehicle, "comet") == 0 ||
                      strcmp(racer->vehicle, "titan") == 0;
    bool status_ok = strcmp(racer->status, "active") == 0 ||
                     strcmp(racer->status, "finished") == 0;
    return track_ok && vehicle_ok && status_ok && racer->skill >= 0 &&
           racer->skill <= 100 && racer->fuel >= 0 && racer->fuel <= 1000 &&
           racer->boost >= 0 && racer->boost <= 20 && racer->progress >= 0 &&
           racer->progress <= 10000;
}

bool dom_is_active(const Racer *racer) {
    return strcmp(racer->status, "active") == 0;
}

int64_t dom_tick_power(Racer *racer) {
    int64_t pace = vehicle_pace(racer->vehicle) + track_modifier(racer->track);
    pace += racer->skill / 10;
    if (racer->fuel >= 5) {
        racer->fuel -= 5;
    } else {
        racer->fuel = 0;
        pace = pace / 2;
        if (pace < 1) {
            pace = 1;
        }
    }
    if (racer->boost > 0 && racer->fuel >= 10) {
        pace += 15;
        racer->fuel -= 10;
        racer->boost -= 1;
    }
    return pace;
}

void dom_advance_one(Racer *racer, int64_t tick) {
    if (!dom_is_active(racer)) {
        return;
    }
    racer->elapsed += 1;
    racer->progress += dom_tick_power(racer);
    if (racer->progress >= 10000) {
        racer->progress = 10000;
        strncpy(racer->status, "finished", STATUS_CAP - 1);
        racer->finish_tick = tick;
    }
}

void dom_format_racer(const Racer *racer, char *out, size_t cap) {
    snprintf(out, cap, "id=%s progress=%" PRId64 " status=%s track=%s vehicle=%s",
             racer->id, racer->progress, racer->status, racer->track, racer->vehicle);
}
