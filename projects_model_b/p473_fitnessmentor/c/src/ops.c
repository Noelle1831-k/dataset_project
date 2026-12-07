#include "common.h"

static const char *const PROFILE_KEYS[5] = {"user", "goal", "level", "equipment", "minutes"};
static const char *const EXERCISE_KEYS[7] = {
    "ex", "name", "muscle", "equipment", "level", "minutes", "intensity"
};

StatusCode ops_register(Registry *registry, Journal *journal, const ParsedLine *line,
                        Output *output) {
    StatusCode status = lex_require(line, PROFILE_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    Profile fresh;
    status = dom_build_profile(line, &fresh);
    if (status != ST_OK) {
        return status;
    }
    Profile *old = reg_get_profile(registry, fresh.user);
    jrn_record_profile(journal, old, fresh.user);
    dom_carry_totals(&fresh, old);
    status = reg_upsert_profile(registry, &fresh);
    if (status != ST_OK) {
        return status;
    }
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "OK REGISTER user=%s goal=%s level=%d minutes=%d",
             fresh.user, fresh.goal, fresh.level, fresh.minutes);
    out_add(output, text);
    return ST_OK;
}

StatusCode ops_add_exercise(Registry *registry, Journal *journal, const ParsedLine *line,
                            Output *output) {
    StatusCode status = lex_require(line, EXERCISE_KEYS, 7);
    if (status != ST_OK) {
        return status;
    }
    Exercise exercise;
    status = dom_build_exercise(line, &exercise);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get_exercise(registry, exercise.ex) != NULL) {
        return ST_DUPLICATE;
    }
    jrn_record_library(journal, reg_exercise_count(registry));
    status = reg_add_exercise(registry, &exercise);
    if (status != ST_OK) {
        return status;
    }
    char text[MAX_LINE];
    snprintf(text, sizeof(text),
             "OK ADDEX ex=%s muscle=%s equipment=%s level=%d minutes=%d intensity=%d",
             exercise.ex, exercise.muscle, exercise.equipment, exercise.level,
             exercise.minutes, exercise.intensity);
    out_add(output, text);
    return ST_OK;
}

StatusCode ops_plan(Registry *registry, const ParsedLine *line, Output *output) {
    static const char *const keys[1] = {"user"};
    StatusCode status = lex_require(line, keys, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *user = lex_arg(line, "user");
    Profile *profile = reg_get_profile(registry, user);
    if (profile == NULL) {
        return ST_NOT_FOUND;
    }
    PlanResult plan = srch_build_plan(registry, profile);
    if (plan.count == 0) {
        return ST_NO_MATCH;
    }
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "PLAN user=%s goal=%s minutes=%lld count=%d score=%lld",
             profile->user, profile->goal, (long long)plan.total_minutes,
             plan.count, (long long)plan.total_score);
    out_add(output, text);
    for (int index = 0; index < plan.count; ++index) {
        PlanItem *item = &plan.items[index];
        snprintf(text, sizeof(text),
                 "ITEM slot=%d ex=%s muscle=%s minutes=%d intensity=%d score=%lld",
                 item->slot, item->exercise.ex, item->exercise.muscle,
                 item->exercise.minutes, item->exercise.intensity,
                 (long long)item->score);
        out_add(output, text);
    }
    return ST_OK;
}

StatusCode ops_log(Registry *registry, Journal *journal, const ParsedLine *line,
                   Output *output) {
    static const char *const keys[4] = {"user", "ex", "reps", "effort"};
    StatusCode status = lex_require(line, keys, 4);
    if (status != ST_OK) {
        return status;
    }
    int64_t reps = 0;
    int64_t effort = 0;
    status = lex_int(line, "reps", 1, 100, &reps);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(line, "effort", 1, 5, &effort);
    if (status != ST_OK) {
        return status;
    }
    Profile *profile = reg_get_profile(registry, lex_arg(line, "user"));
    Exercise *exercise = reg_get_exercise(registry, lex_arg(line, "ex"));
    if (profile == NULL || exercise == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t points = (exercise->intensity * 10 + reps) * effort / 5;
    jrn_record_profile(journal, profile, profile->user);
    int64_t previous_points = profile->points;
    profile->sessions += 1;
    profile->points += points;
    profile->total_minutes += exercise->minutes;
    profile->total_reps += reps;
    profile->total_effort += effort;
    profile->effort_hist[effort] += 1;
    profile->muscle_points[dom_muscle_index(exercise->muscle)] += points;
    char text[MAX_LINE];
    snprintf(text, sizeof(text),
             "OK LOG user=%s ex=%s points=%lld sessions=%lld total_points=%lld",
             profile->user, exercise->ex, (long long)points,
             (long long)profile->sessions, (long long)profile->points);
    out_add(output, text);
    if (points >= 40) {
        snprintf(text, sizeof(text), "ALERT user=%s code=HIGH_EFFORT value=%lld",
                 profile->user, (long long)points);
        out_add(output, text);
    }
    if (previous_points < 500 && profile->points >= 500) {
        snprintf(text, sizeof(text), "ALERT user=%s code=MILESTONE value=%lld",
                 profile->user, (long long)profile->points);
        out_add(output, text);
    }
    return ST_OK;
}
