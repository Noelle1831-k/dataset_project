#include "common.h"

const Body BODIES[] = {
    {"MERCURY", 10, 12}, {"VENUS", 20, 18}, {"EARTH", 30, 20},
    {"MOON", 35, 15}, {"MARS", 45, 25}, {"JUPITER", 70, 40},
    {"IO", 75, 30}, {"EUROPA", 78, 35}, {"SATURN", 95, 45},
    {"TITAN", 100, 38}, {"URANUS", 120, 50}, {"NEPTUNE", 145, 55}
};
const size_t BODY_COUNT = sizeof(BODIES) / sizeof(BODIES[0]);
const char *const BODY_NAMES[] = {
    "MERCURY", "VENUS", "EARTH", "MOON", "MARS", "JUPITER",
    "IO", "EUROPA", "SATURN", "TITAN", "URANUS", "NEPTUNE"
};
const char *const MODE_NAMES[] = {"ORBIT", "LAND", "DEEP"};
const size_t MODE_COUNT = sizeof(MODE_NAMES) / sizeof(MODE_NAMES[0]);
const i64 MODE_BPS[] = {5000, 10000, 15000};
const char *const UPGRADE_NAMES[] = {"FUEL", "HULL", "LAB"};
const size_t UPGRADE_COUNT = sizeof(UPGRADE_NAMES) / sizeof(UPGRADE_NAMES[0]);
const i64 UPGRADE_COSTS[] = {100, 80, 150};

const Body *dom_body(const char *name) {
    for (size_t index = 0; index < BODY_COUNT; ++index) {
        if (strcmp(BODIES[index].name, name) == 0) return &BODIES[index];
    }
    return NULL;
}

i64 dom_route_cost(const char *origin, const char *target) {
    const Body *left = dom_body(origin);
    const Body *right = dom_body(target);
    if (left == NULL || right == NULL) return 2;
    const i64 delta = left->dist > right->dist ? left->dist - right->dist : right->dist - left->dist;
    return delta / 3 < 2 ? 2 : delta / 3;
}

i64 dom_scan_gain(const char *body, const char *mode, i64 lab) {
    const Body *world = dom_body(body);
    if (world == NULL) return 0;
    i64 multiplier = 0;
    for (size_t index = 0; index < MODE_COUNT; ++index) {
        if (strcmp(MODE_NAMES[index], mode) == 0) multiplier = MODE_BPS[index];
    }
    const i64 base_gain = world->base * multiplier / 10000;
    return base_gain + base_gain * lab * 10 / 100;
}

i64 dom_deep_damage(const char *body) {
    const Body *world = dom_body(body);
    return world == NULL ? 0 : world->base / 20;
}

void dom_init_mission(Mission *mission, const char *mid, const char *at,
                      i64 fuel, i64 hull, i64 credits) {
    memset(mission, 0, sizeof(*mission));
    strcpy(mission->mid, mid);
    strcpy(mission->at, at);
    mission->fuel = fuel;
    mission->fuel_max = fuel > 40 ? fuel : 40;
    mission->hull = hull;
    mission->hull_max = 100;
    mission->credits = credits;
}
