#include "common.h"

static bool in_list(const char *value, const char *const *items, int count)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(value, items[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_valid_athlete_id(const char *value)
{
    if (value == NULL) {
        return false;
    }
    size_t length = strlen(value);
    if (length == 0 || length > 16) {
        return false;
    }
    char first = value[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = value[i];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
              || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool dom_is_sport(const char *value)
{
    static const char *const values[] = {"RUN", "SWIM", "CYCLE", "ROW"};
    return in_list(value, values, 4);
}

bool dom_is_equipment(const char *value)
{
    static const char *const values[] = {"NONE", "BASIC", "ADVANCED"};
    return in_list(value, values, 3);
}

bool dom_is_goal(const char *value)
{
    static const char *const values[] = {
        "ENDURANCE", "SPEED", "STRENGTH", "RECOVERY"
    };
    return in_list(value, values, 4);
}

int64_t dom_plan_target(int64_t minutes, int64_t readiness)
{
    return (minutes * (readiness + 20)) / 10;
}

void dom_build_athlete(Athlete *out, const char *id, const char *sport,
                       const char *equipment)
{
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->sport, sizeof(out->sport), "%s", sport);
    snprintf(out->equipment, sizeof(out->equipment), "%s", equipment);
}

static int base_sets(const char *goal)
{
    if (strcmp(goal, "ENDURANCE") == 0) return 3;
    if (strcmp(goal, "SPEED") == 0) return 4;
    if (strcmp(goal, "STRENGTH") == 0) return 5;
    return 2;
}

static int base_reps(const char *goal)
{
    if (strcmp(goal, "ENDURANCE") == 0) return 12;
    if (strcmp(goal, "SPEED") == 0) return 8;
    if (strcmp(goal, "STRENGTH") == 0) return 6;
    return 10;
}

void dom_build_plan(Plan *out, const char *plan_id, const char *athlete_id,
                    const char *goal, int64_t readiness, int64_t minutes,
                    const char *equipment)
{
    int level = strcmp(equipment, "BASIC") == 0 ? 1
                : strcmp(equipment, "ADVANCED") == 0 ? 2 : 0;
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", plan_id);
    snprintf(out->athlete_id, sizeof(out->athlete_id), "%s", athlete_id);
    snprintf(out->goal, sizeof(out->goal), "%s", goal);
    out->sets = base_sets(goal) + level;
    out->reps = base_reps(goal) + level * 2;
    out->target = dom_plan_target(minutes, readiness);
    out->status = 0;
}
