#include "common.h"

typedef struct {
    const char *name;
    int64_t bonus;
} CarProfile;

static const CarProfile CARS[] = {
    {"ae86", 8}, {"s15", 6}, {"rx7", 10}
};

bool dom_valid_car(const char *car) {
    for (size_t index = 0; index < sizeof(CARS) / sizeof(CARS[0]); index++) {
        if (strcmp(CARS[index].name, car) == 0) {
            return true;
        }
    }
    return false;
}

static int64_t car_bonus(const char *car) {
    for (size_t index = 0; index < sizeof(CARS) / sizeof(CARS[0]); index++) {
        if (strcmp(CARS[index].name, car) == 0) {
            return CARS[index].bonus;
        }
    }
    return 0;
}

int64_t dom_score(const char *car, int64_t speed, int64_t angle, int64_t combo) {
    return speed * angle * combo + car_bonus(car) * 10 + combo * 25;
}

const char *dom_classify(int64_t score, int64_t combo) {
    if (combo >= 5 && score >= 15000) {
        return "LEGEND";
    }
    if (score >= 8000) {
        return "PRO";
    }
    return "ROOKIE";
}

bool dom_build(const char *driver, const char *car, int64_t speed, int64_t angle,
               int64_t combo, Run *out) {
    if (!dom_valid_car(car)) {
        return false;
    }
    snprintf(out->driver, sizeof(out->driver), "%s", driver);
    snprintf(out->car, sizeof(out->car), "%s", car);
    snprintf(out->grade, sizeof(out->grade), "%s", dom_classify(
        dom_score(car, speed, angle, combo), combo));
    out->speed = speed;
    out->angle = angle;
    out->combo = combo;
    out->score = dom_score(car, speed, angle, combo);
    return true;
}
