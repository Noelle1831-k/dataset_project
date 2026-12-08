#include "common.h"

static void dom_fail(char *err, size_t cap, const char *code) {
    snprintf(err, cap, "%s", code);
}

bool dom_valid_ident(const char *text) {
    const size_t length = strlen(text);
    if (length == 0 || length > ID_MAX) {
        return false;
    }
    const char first = text[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    for (size_t index = 1; index < length; ++index) {
        const char value = text[index];
        const bool alpha = (value >= 'A' && value <= 'Z') ||
                           (value >= 'a' && value <= 'z');
        const bool digit = value >= '0' && value <= '9';
        if (!alpha && !digit && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

int64_t dom_max_hp(int64_t armor) {
    return 80 + armor * 15;
}

StatusCode dom_build_target(const char *ident, int64_t distance, int64_t threat,
                            int64_t priority, int64_t armor, Target *target,
                            char *err, size_t err_cap) {
    if (!dom_valid_ident(ident)) {
        dom_fail(err, err_cap, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (distance < 100 || distance > 2500 || threat < 0 || threat > 100 ||
        priority < 1 || priority > 5 || armor < 0 || armor > 20) {
        dom_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    memset(target, 0, sizeof(*target));
    snprintf(target->ident, sizeof(target->ident), "%s", ident);
    target->distance = distance;
    target->threat = threat;
    target->priority = priority;
    target->armor = armor;
    target->hp = dom_max_hp(armor);
    target->state = TS_ACTIVE;
    return ST_OK;
}

int64_t dom_ident_checksum(const char *ident) {
    int64_t total = 0;
    const size_t length = strlen(ident);
    for (size_t index = 0; index < length; ++index) {
        total += (int64_t)(index + 1) * (int64_t)ident[index];
    }
    return total;
}

const char *dom_target_label(TargetState state) {
    return state == TS_ACTIVE ? "ACTIVE" : "ELIMINATED";
}

const char *dom_mission_label(MissionState state) {
    if (state == MS_FAILED) {
        return "FAILED";
    }
    if (state == MS_COMPLETED) {
        return "COMPLETED";
    }
    return "ACTIVE";
}

Mission dom_make_mission(void) {
    Mission mission;
    memset(&mission, 0, sizeof(mission));
    mission.initialized = false;
    mission.difficulty = 2;
    mission.wind = 0;
    mission.visibility = 80;
    mission.ammo = 30;
    mission.seed = 0;
    mission.state = MS_ACTIVE;
    return mission;
}
