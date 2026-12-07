#include "common.h"

typedef struct {
    const char *name;
    ClassProfile profile;
} ProfileRow;

static const ProfileRow PROFILES[] = {
    {"TRACEUR", {2, 3, 0, 0}},
    {"GUNNER", {0, 1, 3, 0}},
    {"MEDIC", {1, 2, 1, 0}},
    {"SCAV", {1, 2, 0, 2}},
};

static const ProfileRow *profile_row(const char *archetype) {
    size_t total = sizeof(PROFILES) / sizeof(PROFILES[0]);
    for (size_t index = 0; index < total; ++index) {
        if (strcmp(PROFILES[index].name, archetype) == 0) {
            return &PROFILES[index];
        }
    }
    return NULL;
}

bool dom_class_known(const char *archetype) {
    return profile_row(archetype) != NULL;
}

const ClassProfile *dom_profile(const char *archetype) {
    const ProfileRow *row = profile_row(archetype);
    if (row == NULL) {
        return NULL;
    }
    return &row->profile;
}

int64_t dom_score(const Runner *runner) {
    int64_t total = runner->distance * 2 + runner->kills * 25 +
                    runner->supplies * 3 + runner->health;
    if (strcmp(runner->status, "EXTRACTED") == 0) {
        total += 300;
    } else if (strcmp(runner->status, "DOWNED") == 0) {
        total /= 2;
    }
    return total;
}

void dom_refresh(Runner *runner) {
    if (runner->health <= 0) {
        runner->health = 0;
        runner->stamina = 0;
        strcpy(runner->status, "DOWNED");
    } else if (runner->distance >= SAFE_DISTANCE) {
        strcpy(runner->status, "EXTRACTED");
    } else {
        strcpy(runner->status, "ACTIVE");
    }
    runner->score = dom_score(runner);
}

Runner dom_build(const char *rid, const char *archetype, int64_t pace, int64_t health) {
    Runner runner;
    const ClassProfile *profile = dom_profile(archetype);
    memset(&runner, 0, sizeof(runner));
    snprintf(runner.rid, sizeof(runner.rid), "%s", rid);
    snprintf(runner.archetype, sizeof(runner.archetype), "%s", archetype);
    runner.pace = pace;
    runner.health = health;
    runner.stamina = 24 + pace * 2;
    if (runner.stamina > STAMINA_CAP) {
        runner.stamina = STAMINA_CAP;
    }
    runner.supplies = 4 + (profile != NULL ? profile->supply : 0);
    snprintf(runner.status, sizeof(runner.status), "ACTIVE");
    return dom_refresh(&runner), runner;
}
