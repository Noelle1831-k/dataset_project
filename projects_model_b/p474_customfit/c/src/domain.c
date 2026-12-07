#include "common.h"

static const Exercise CATALOG[] = {
    {"E01", "Squat", "strength", 1, 0, 6},
    {"E02", "PushUp", "strength", 1, 0, 5},
    {"E03", "Plank", "core", 1, 0, 4},
    {"E04", "Lunge", "strength", 2, 0, 7},
    {"E05", "Burpee", "cardio", 2, 0, 8},
    {"E06", "JumpRope", "cardio", 2, 1, 7},
    {"E07", "Row", "strength", 2, 1, 9},
    {"E08", "Run", "cardio", 1, 0, 8},
    {"E09", "Deadlift", "strength", 3, 2, 12},
    {"E10", "BenchPress", "strength", 3, 2, 11},
    {"E11", "KettlebellSwing", "cardio", 2, 1, 9},
    {"E12", "YogaFlow", "mobility", 1, 0, 4},
    {"E13", "HipMobility", "mobility", 1, 0, 3},
    {"E14", "Cycling", "cardio", 1, 1, 6},
    {"E15", "PullUp", "strength", 3, 1, 10},
    {"E16", "Stretch", "mobility", 1, 0, 2}
};

static const char *const STRENGTH[] = {"E01", "E02", "E03", "E04", "E07", "E09", "E10", "E15"};
static const char *const ENDURANCE[] = {"E08", "E14", "E06", "E05", "E11"};
static const char *const WEIGHT_LOSS[] = {"E05", "E08", "E06", "E14", "E11", "E01", "E04"};
static const char *const MOBILITY[] = {"E12", "E13", "E16", "E03", "E08"};

const Exercise *dom_catalog(int *count) {
    if (count != NULL) *count = (int)(sizeof(CATALOG) / sizeof(CATALOG[0]));
    return CATALOG;
}

const Exercise *dom_find(const char *code) {
    for (size_t i = 0; i < sizeof(CATALOG) / sizeof(CATALOG[0]); ++i) {
        if (strcmp(CATALOG[i].code, code) == 0) return &CATALOG[i];
    }
    return NULL;
}

int dom_equipment_rank(const char *equipment) {
    if (strcmp(equipment, "basic") == 0) return 1;
    if (strcmp(equipment, "gym") == 0) return 2;
    return 0;
}

int dom_seed(const char *user_id) {
    int total = 0;
    for (size_t i = 0; user_id[i] != '\0'; ++i) total += (int)user_id[i];
    return total % 16;
}

int dom_eligible(const char *goal, int level, const char *equipment,
                 Exercise *out, int capacity) {
    const char *const *codes = STRENGTH;
    int n_codes = (int)(sizeof(STRENGTH) / sizeof(STRENGTH[0]));
    if (strcmp(goal, "endurance") == 0) {
        codes = ENDURANCE;
        n_codes = (int)(sizeof(ENDURANCE) / sizeof(ENDURANCE[0]));
    } else if (strcmp(goal, "weight_loss") == 0) {
        codes = WEIGHT_LOSS;
        n_codes = (int)(sizeof(WEIGHT_LOSS) / sizeof(WEIGHT_LOSS[0]));
    } else if (strcmp(goal, "mobility") == 0) {
        codes = MOBILITY;
        n_codes = (int)(sizeof(MOBILITY) / sizeof(MOBILITY[0]));
    }
    int rank = dom_equipment_rank(equipment);
    int n = 0;
    for (int i = 0; i < n_codes && n < capacity; ++i) {
        const Exercise *exercise = dom_find(codes[i]);
        if (exercise != NULL && exercise->min_level <= level && exercise->equipment <= rank) {
            out[n++] = *exercise;
        }
    }
    return n;
}

void dom_build_user(User *user, const char *id, int level, const char *goal,
                    int days, int minutes, const char *equipment, int adherence) {
    memset(user, 0, sizeof(*user));
    snprintf(user->id, sizeof(user->id), "%s", id);
    user->level = level;
    snprintf(user->goal, sizeof(user->goal), "%s", goal);
    user->days = days;
    user->minutes = minutes;
    snprintf(user->equipment, sizeof(user->equipment), "%s", equipment);
    user->adherence = adherence;
    user->revision = 1;
    user->used = true;
}

StatusCode dom_build_plan(User *user, const char *plan_id, Plan *plan) {
    Exercise pool[16];
    int pool_n = dom_eligible(user->goal, user->level, user->equipment, pool, 16);
    if (pool_n == 0) return ST_EMPTY;
    int count = 2 + (user->minutes >= 60 ? 1 : 0) + (user->level >= 4 ? 1 : 0);
    if (count > 4) count = 4;
    int seed = dom_seed(user->id);
    memset(plan, 0, sizeof(*plan));
    plan->exists = true;
    snprintf(plan->plan_id, sizeof(plan->plan_id), "%s", plan_id);
    plan->revision = user->revision;
    plan->rest_days = 7 - user->days;
    plan->weekly_minutes = user->minutes * user->days;
    plan->n_sessions = user->days;
    for (int day = 1; day <= user->days; ++day) {
        const Exercise *chosen[4];
        int chosen_n = 0;
        for (int slot = 0; slot < count; ++slot) {
            int index = (seed + 3 * day + 5 * slot) % pool_n;
            int hops = 0;
            while (hops < pool_n) {
                bool duplicate = false;
                for (int i = 0; i < chosen_n; ++i) {
                    if (strcmp(chosen[i]->code, pool[index].code) == 0) duplicate = true;
                }
                if (!duplicate) break;
                index = (index + 1) % pool_n;
                hops++;
            }
            chosen[chosen_n++] = &pool[index];
        }
        Session *session = &plan->sessions[day - 1];
        session->day = day;
        session->minutes = user->minutes;
        session->load = user->minutes / 10;
        for (int i = 0; i < chosen_n; ++i) {
            session->load += chosen[i]->load;
            if (i > 0) strncat(session->routine, "+", sizeof(session->routine) - strlen(session->routine) - 1);
            strncat(session->routine, chosen[i]->code, sizeof(session->routine) - strlen(session->routine) - 1);
        }
        plan->total_load += session->load;
    }
    return ST_OK;
}
