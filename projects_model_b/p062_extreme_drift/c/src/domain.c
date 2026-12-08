#include "common.h"

typedef struct {
    const char *code;
    TrackProfile profile;
} TrackRow;

static const TrackRow kTracks[] = {
    {"COAST", {150, 240, 30, 60, 100}},
    {"CANYON", {170, 280, 35, 65, 112}},
    {"HARBOR", {120, 200, 25, 50, 95}},
    {"ALPINE", {140, 230, 40, 70, 108}},
    {"NEON", {200, 320, 30, 55, 120}},
};

bool dom_is_class(const char *name)
{
    return strcmp(name, "RWD") == 0 || strcmp(name, "AWD") == 0 || strcmp(name, "FWD") == 0;
}

const TrackProfile *dom_track_profile(const char *code)
{
    size_t index = 0;
    for (index = 0; index < sizeof(kTracks) / sizeof(kTracks[0]); index++) {
        if (strcmp(kTracks[index].code, code) == 0) {
            return &kTracks[index].profile;
        }
    }
    return NULL;
}

int64_t dom_clamp(int64_t value, int64_t lo, int64_t hi)
{
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

StatusCode dom_create_driver(const char *id, const char *car_class, int64_t grip,
                             int64_t power, DriftDriver *out)
{
    if (!dom_is_class(car_class)) {
        return ST_BAD_ARG;
    }
    if (grip < 0 || grip > 1000 || power < 0 || power > 1000) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->car_class, sizeof(out->car_class), "%s", car_class);
    out->grip = grip;
    out->power = power;
    snprintf(out->grade, sizeof(out->grade), "%s", "NONE");
    return ST_OK;
}

const char *dom_tier_for(int64_t total)
{
    if (total >= 10000000) {
        return "ELITE";
    }
    if (total >= 1000000) {
        return "PRO";
    }
    return "ROOKIE";
}

int64_t dom_control(const DriftDriver *driver, const TrackProfile *profile, int64_t angle,
                    int64_t taps)
{
    int64_t control = 1000;
    int64_t delta = 0;
    if (angle < profile->lo_angle) {
        control -= (profile->lo_angle - angle) * 25;
    } else if (angle > profile->hi_angle) {
        control -= (angle - profile->hi_angle) * 25;
    }
    delta = taps - 3;
    if (delta < 0) {
        delta = -delta;
    }
    control -= delta * 60;
    if (driver->grip < 400) {
        control -= (400 - driver->grip) * 2;
    }
    if (driver->power < 350) {
        control -= (350 - driver->power) * 2;
    }
    return dom_clamp(control, 0, 1000);
}

RunResult dom_score_run(const DriftDriver *driver, const Session *session, int64_t sector,
                        int64_t speed, int64_t angle, int64_t taps)
{
    RunResult result;
    const TrackProfile *profile = dom_track_profile(session->track);
    int64_t control = 0;
    bool in_band = false;
    int64_t dist = 0;
    int64_t bonus = 30;
    int64_t smult = 0;
    int64_t score = 0;
    bool spin = false;
    result.score = 0;
    snprintf(result.grade, sizeof(result.grade), "%s", "MESSY");
    result.spin = false;
    if (profile == NULL) {
        return result;
    }
    control = dom_control(driver, profile, angle, taps);
    in_band = speed >= profile->lo_speed && speed <= profile->hi_speed;
    if (in_band) {
        bonus = 30;
    } else {
        dist = speed < profile->lo_speed ? profile->lo_speed - speed : speed - profile->hi_speed;
        bonus = -(dist * 3 / 2);
        if (bonus < -80) {
            bonus = -80;
        }
    }
    smult = 100 + bonus;
    score = speed * (200 + control) * smult / 100;
    score = score * profile->multiplier / 100;
    score = score * (100 + (sector - 1) * 15) / 100;
    if (strcmp(driver->car_class, "RWD") == 0) {
        score = score * 125 / 100;
    } else if (strcmp(driver->car_class, "AWD") == 0) {
        score = score * 110 / 100;
    } else {
        score = score * 100 / 100;
    }
    score = score * (600 + driver->grip) / 1000;
    score = score * (600 + driver->power) / 1000;
    score = score * (800 + session->surface_grip) / 1000;
    spin = (driver->grip < 250 && speed > 200) || taps > 7 || angle > 80 || angle < 10;
    result.score = score;
    if (spin) {
        result.score = score / 2;
        snprintf(result.grade, sizeof(result.grade), "%s", "SPIN");
        result.spin = true;
        return result;
    }
    if (control >= 900 && in_band && taps == 3) {
        result.score = score * 125 / 100;
        snprintf(result.grade, sizeof(result.grade), "%s", "PERFECT");
        return result;
    }
    if (control >= 700) {
        result.score = score * 110 / 100;
        snprintf(result.grade, sizeof(result.grade), "%s", "CLEAN");
        return result;
    }
    return result;
}
