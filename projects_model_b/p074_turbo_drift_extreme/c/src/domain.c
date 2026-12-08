#include "common.h"

static bool ascii_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9');
}

static int64_t track_multiplier(const char *track) {
    if (strcmp(track, "COAST") == 0) {
        return 100;
    }
    if (strcmp(track, "HARBOR") == 0) {
        return 110;
    }
    if (strcmp(track, "CANYON") == 0) {
        return 125;
    }
    if (strcmp(track, "NIGHT") == 0) {
        return 90;
    }
    return 0;
}

bool dom_normalize_car(const char *value, char output[13]) {
    size_t length;
    if (value == NULL) {
        return false;
    }
    length = strlen(value);
    if (length < 1 || length > 12) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = value[index];
        if (!ascii_alnum(ch) && ch != '_') {
            return false;
        }
        output[index] = ascii_alnum(ch) && ch >= 'a' ? (char)(ch - 'a' + 'A') : ch;
    }
    output[length] = '\0';
    return true;
}

bool dom_normalize_track(const char *value, char output[13]) {
    if (value == NULL || strlen(value) > 12) {
        return false;
    }
    for (size_t index = 0; value[index] != '\0'; index++) {
        char ch = value[index];
        output[index] = ch >= 'a' && ch <= 'z' ? (char)(ch - 'a' + 'A') : ch;
    }
    output[strlen(value)] = '\0';
    return track_multiplier(output) != 0;
}

Driver dom_build_driver(const char *id, const char *car, int64_t grip, int64_t power,
                        int64_t style) {
    Driver driver;
    size_t index;
    memset(&driver, 0, sizeof(driver));
    for (index = 0; id[index] != '\0' && index < sizeof(driver.id) - 1; index++) {
        char ch = id[index];
        driver.id[index] = ch >= 'A' && ch <= 'Z' ? (char)(ch - 'A' + 'a') : ch;
    }
    driver.id[index] = '\0';
    snprintf(driver.car, sizeof(driver.car), "%s", car);
    driver.grip = grip;
    driver.power = power;
    driver.style = style;
    return driver;
}

int64_t dom_score_run(const Driver *driver, const char *track, int64_t entry,
                      int64_t angle, int64_t combo, int64_t clean) {
    int64_t pressure = driver->grip + driver->power;
    int64_t raw = (entry * angle * (100 + pressure)) / 1000;
    int64_t multiplier = track_multiplier(track);
    int64_t technique = combo * (10 + driver->style);
    int64_t control = clean == 1 ? entry : 0;
    return (raw * multiplier) / 100 + technique + control;
}

void dom_apply_run(Driver *driver, int64_t points) {
    driver->runs += 1;
    driver->total += points;
    if (points > driver->best) {
        driver->best = points;
    }
}
