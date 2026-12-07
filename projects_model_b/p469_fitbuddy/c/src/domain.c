#include "common.h"

static const Exercise CATALOG[] = {
    {"E01", "CARDIO", 1, 0, 5},
    {"E02", "CARDIO", 2, 4, 5},
    {"E03", "CARDIO", 3, 4, 5},
    {"E04", "LEGS", 3, 0, 7},
    {"E05", "LEGS", 5, 8, 2},
    {"E06", "CHEST", 2, 0, 6},
    {"E07", "CHEST", 4, 1, 2},
    {"E08", "BACK", 3, 2, 3},
    {"E09", "BACK", 4, 2, 6},
    {"E10", "CORE", 2, 16, 7},
    {"E11", "CORE", 1, 0, 3},
    {"E12", "FULL", 1, 16, 5},
    {"E13", "FULL", 3, 1, 5}
};

void resp_init(Response *response) {
    response->count = 0;
}

void resp_add(Response *response, const char *line) {
    if (response->count >= MAX_RESPONSE_LINES) {
        return;
    }
    snprintf(response->rows[response->count], MAX_LINE_BYTES, "%s", line);
    response->count++;
}

const Exercise *dom_catalog(int *count) {
    *count = (int)(sizeof(CATALOG) / sizeof(CATALOG[0]));
    return CATALOG;
}

const Exercise *dom_find_exercise(const char *ex_id) {
    int count = 0;
    const Exercise *catalog = dom_catalog(&count);
    for (int index = 0; index < count; index++) {
        if (strcmp(catalog[index].ex_id, ex_id) == 0) {
            return &catalog[index];
        }
    }
    return NULL;
}

unsigned dom_goal_bit(const char *goal) {
    if (strcmp(goal, "WL") == 0) {
        return 1u;
    }
    if (strcmp(goal, "MG") == 0) {
        return 2u;
    }
    if (strcmp(goal, "EN") == 0) {
        return 4u;
    }
    return 0u;
}

bool dom_supports_goal(const Exercise *exercise, const char *goal) {
    return (exercise->goals & dom_goal_bit(goal)) != 0u;
}

StatusCode dom_validate_goal(const char *token, char *goal) {
    static const char *const options[] = {"WL", "MG", "EN"};
    return lex_choice(token, options, 3, goal, 4);
}

StatusCode dom_validate_level(int64_t value, int *level) {
    if (value < LEVEL_MIN || value > LEVEL_MAX) {
        return ST_DOMAIN;
    }
    *level = (int)value;
    return ST_OK;
}

StatusCode dom_validate_equipment(int64_t value, int *equipment) {
    if (value < 0 || value > EQUIP_MAX) {
        return ST_DOMAIN;
    }
    *equipment = (int)value;
    return ST_OK;
}

StatusCode dom_build_user(const char *uid, const char *goal_token,
                          int64_t level, int64_t equipment, User *user) {
    StatusCode status;
    char goal[4];
    memset(user, 0, sizeof(User));
    status = dom_validate_goal(goal_token, goal);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_level(level, &user->level);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_equipment(equipment, &user->equipment);
    if (status != ST_OK) {
        return status;
    }
    snprintf(user->uid, sizeof(user->uid), "%s", uid);
    snprintf(user->goal, sizeof(user->goal), "%s", goal);
    return ST_OK;
}

int dom_goal_rank(const char *goal, const char *muscle) {
    static const char *const loss[] = {"CARDIO", "FULL", "CORE", "LEGS", "CHEST", "BACK"};
    static const char *const gain[] = {"CHEST", "BACK", "LEGS", "CORE", "FULL", "CARDIO"};
    static const char *const endurance[] = {"CARDIO", "FULL", "LEGS", "BACK", "CORE", "CHEST"};
    const char *const *order = loss;
    if (strcmp(goal, "MG") == 0) {
        order = gain;
    } else if (strcmp(goal, "EN") == 0) {
        order = endurance;
    }
    for (int index = 0; index < 6; index++) {
        if (strcmp(order[index], muscle) == 0) {
            return index + 1;
        }
    }
    return 7;
}

int64_t dom_load_for(const Exercise *exercise, int64_t minutes, int64_t rpe) {
    return minutes * rpe * (10 + 2 * exercise->intensity) / 10;
}
