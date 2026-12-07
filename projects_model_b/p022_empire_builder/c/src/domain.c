#include "common.h"

bool dom_valid_id(const char *value) {
    size_t len = 0;
    size_t index = 0;
    if (value == NULL) return false;
    len = strlen(value);
    if (len == 0 || len > 8) return false;
    for (index = 0; index < len; index++) {
        if (!isalnum((unsigned char)value[index]) && value[index] != '_') return false;
    }
    return true;
}

bool dom_valid_type(const char *value) {
    return value != NULL && (strcmp(value, "farm") == 0 || strcmp(value, "mine") == 0 ||
                             strcmp(value, "barracks") == 0);
}

BuildSpec dom_spec(const char *kind) {
    BuildSpec spec = {0, 0, 0, 0, 0};
    if (kind != NULL && strcmp(kind, "farm") == 0) {
        spec = (BuildSpec){150, 100, 30, 40, 0};
    } else if (kind != NULL && strcmp(kind, "mine") == 0) {
        spec = (BuildSpec){250, 60, 50, 0, 60};
    } else if (kind != NULL && strcmp(kind, "barracks") == 0) {
        spec = (BuildSpec){300, 200, 80, 0, 0};
    }
    return spec;
}

int64_t dom_building_score(const Building *building) {
    return dom_spec(building->type).score + (int64_t)building->level * 10;
}

int64_t dom_raid_defense(const char *target) {
    int64_t total = 0;
    size_t index = 0;
    size_t len = target == NULL ? 0 : strlen(target);
    for (index = 0; index < len; index++) total += (unsigned char)target[index];
    return 25 + (total * 17 + (int64_t)len * 31) % 150;
}
