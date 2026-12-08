#include "common.h"

static const char *CAR_MODELS[] = {"APEX", "VORTEX", "NOVA", "PHANTOM"};

static void uppercase_copy(char *out, size_t capacity, const char *raw) {
    size_t index = 0;
    while (raw[index] != '\0' && index + 1 < capacity) {
        char ch = raw[index];
        out[index] = (char)(ch >= 'a' && ch <= 'z' ? ch - 'a' + 'A' : ch);
        ++index;
    }
    out[index] = '\0';
}

bool dom_normalize_id(const char *raw, char out[FURY_ID_CAP]) {
    size_t length = strlen(raw);
    if (length < 1 || length > 24) {
        return false;
    }
    char text[FURY_ID_CAP];
    uppercase_copy(text, sizeof(text), raw);
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_') {
            return false;
        }
    }
    snprintf(out, FURY_ID_CAP, "%s", text);
    return true;
}

bool dom_normalize_car(const char *raw, char out[FURY_CAR_CAP]) {
    char text[FURY_CAR_CAP];
    uppercase_copy(text, sizeof(text), raw);
    for (size_t index = 0; index < sizeof(CAR_MODELS) / sizeof(CAR_MODELS[0]); ++index) {
        if (strcmp(text, CAR_MODELS[index]) == 0) {
            snprintf(out, FURY_CAR_CAP, "%s", text);
            return true;
        }
    }
    return false;
}

int64_t dom_score(int64_t speed, int64_t grip, int64_t boost, int64_t laps) {
    return ((speed * 5 + grip * 3 + boost * 2) * laps) / 10;
}

int64_t dom_lap(int64_t speed, int64_t grip, int64_t boost) {
    return 100000 / (speed + grip + boost);
}

DriverClass dom_classify(int64_t points) {
    if (points >= 1000) {
        return CLASS_ACE;
    }
    if (points >= 400) {
        return CLASS_PRO;
    }
    return CLASS_ROOKIE;
}

const char *dom_class_name(DriverClass driver_class) {
    if (driver_class == CLASS_ACE) {
        return "ACE";
    }
    if (driver_class == CLASS_PRO) {
        return "PRO";
    }
    return "ROOKIE";
}

Racer dom_make_racer(const char *id, const char *car, int64_t speed, int64_t grip) {
    Racer racer;
    memset(&racer, 0, sizeof(racer));
    snprintf(racer.id, sizeof(racer.id), "%s", id);
    snprintf(racer.car, sizeof(racer.car), "%s", car);
    racer.speed = speed;
    racer.grip = grip;
    return racer;
}
