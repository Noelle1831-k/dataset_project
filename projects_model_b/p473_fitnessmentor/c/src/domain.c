#include "common.h"

const char *const DOM_GOALS[3] = {"strength", "endurance", "mobility"};
const char *const DOM_EQUIPMENT[5] = {"none", "bands", "dumbbells", "barbell", "bench"};
const char *const DOM_MUSCLES[5] = {"upper", "lower", "core", "full", "cardio"};
const char *const DOM_METRICS[3] = {"points", "minutes", "sessions"};

static void dom_copy(char *target, size_t capacity, const char *source) {
    snprintf(target, capacity, "%s", source);
}

int dom_muscle_index(const char *muscle) {
    for (int index = 0; index < 5; ++index) {
        if (strcmp(muscle, DOM_MUSCLES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int dom_metric_index(const char *metric) {
    for (int index = 0; index < 3; ++index) {
        if (strcmp(metric, DOM_METRICS[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int dom_muscle_weight(const char *goal, const char *muscle) {
    static const int weights[3][5] = {
        {40, 40, 25, 20, 5},
        {10, 30, 20, 20, 40},
        {10, 20, 40, 35, 5},
    };
    int goalIndex = -1;
    for (int index = 0; index < 3; ++index) {
        if (strcmp(goal, DOM_GOALS[index]) == 0) {
            goalIndex = index;
        }
    }
    int muscleIndex = dom_muscle_index(muscle);
    if (goalIndex < 0 || muscleIndex < 0) {
        return 0;
    }
    return weights[goalIndex][muscleIndex];
}

StatusCode dom_build_profile(const ParsedLine *line, Profile *out) {
    const char *user = NULL;
    const char *goal = NULL;
    const char *equipment = NULL;
    int64_t level = 0;
    int64_t minutes = 0;
    StatusCode status = lex_id(line, "user", MAX_ID, &user);
    if (status != ST_OK) return status;
    status = lex_choice(line, "goal", DOM_GOALS, 3, &goal);
    if (status != ST_OK) return status;
    status = lex_int(line, "level", 1, 5, &level);
    if (status != ST_OK) return status;
    status = lex_choice(line, "equipment", DOM_EQUIPMENT, 5, &equipment);
    if (status != ST_OK) return status;
    status = lex_int(line, "minutes", 10, 180, &minutes);
    if (status != ST_OK) return status;
    memset(out, 0, sizeof(*out));
    dom_copy(out->user, sizeof(out->user), user);
    dom_copy(out->goal, sizeof(out->goal), goal);
    dom_copy(out->equipment, sizeof(out->equipment), equipment);
    out->level = (int)level;
    out->minutes = (int)minutes;
    out->active = true;
    return ST_OK;
}

StatusCode dom_build_exercise(const ParsedLine *line, Exercise *out) {
    const char *ex = NULL;
    const char *name = NULL;
    const char *muscle = NULL;
    const char *equipment = NULL;
    int64_t level = 0;
    int64_t minutes = 0;
    int64_t intensity = 0;
    StatusCode status = lex_id(line, "ex", MAX_ID, &ex);
    if (status != ST_OK) return status;
    status = lex_id(line, "name", MAX_ID, &name);
    if (status != ST_OK) return status;
    status = lex_choice(line, "muscle", DOM_MUSCLES, 5, &muscle);
    if (status != ST_OK) return status;
    status = lex_choice(line, "equipment", DOM_EQUIPMENT, 5, &equipment);
    if (status != ST_OK) return status;
    status = lex_int(line, "level", 1, 5, &level);
    if (status != ST_OK) return status;
    status = lex_int(line, "minutes", 5, 60, &minutes);
    if (status != ST_OK) return status;
    status = lex_int(line, "intensity", 1, 5, &intensity);
    if (status != ST_OK) return status;
    memset(out, 0, sizeof(*out));
    dom_copy(out->ex, sizeof(out->ex), ex);
    dom_copy(out->name, sizeof(out->name), name);
    dom_copy(out->muscle, sizeof(out->muscle), muscle);
    dom_copy(out->equipment, sizeof(out->equipment), equipment);
    out->level = (int)level;
    out->minutes = (int)minutes;
    out->intensity = (int)intensity;
    return ST_OK;
}

void dom_clone_profile(Profile *target, const Profile *source) {
    *target = *source;
}

void dom_carry_totals(Profile *target, const Profile *source) {
    if (source == NULL) {
        return;
    }
    target->sessions = source->sessions;
    target->points = source->points;
    target->total_minutes = source->total_minutes;
    target->total_reps = source->total_reps;
    target->total_effort = source->total_effort;
    for (int index = 0; index < 6; ++index) {
        target->effort_hist[index] = source->effort_hist[index];
    }
    for (int index = 0; index < 5; ++index) {
        target->muscle_points[index] = source->muscle_points[index];
    }
}

bool dom_is_compatible(const Profile *profile, const Exercise *exercise) {
    bool gear = strcmp(exercise->equipment, "none") == 0
        || strcmp(exercise->equipment, profile->equipment) == 0;
    return gear && exercise->level <= profile->level + 1;
}
