#include "common.hpp"

namespace engine {
using namespace std;

static const char *SPORTS[] = {"RUN", "SWIM", "CYCLE", "ROW"};
static const char *EQUIPMENT[] = {"NONE", "BASIC", "ADVANCED"};
static const char *GOALS[] = {"ENDURANCE", "SPEED", "STRENGTH", "RECOVERY"};

static bool in_list(const string &value, const char *const *items, int count) {
    for (int i = 0; i < count; ++i) {
        if (value == items[i]) {
            return true;
        }
    }
    return false;
}

bool dom_valid_athlete_id(const string &value) {
    if (value.empty() || value.size() > 16) {
        return false;
    }
    char first = value[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    for (char ch : value) {
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
                  || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool dom_is_sport(const string &value) {
    return in_list(value, SPORTS, 4);
}

bool dom_is_equipment(const string &value) {
    return in_list(value, EQUIPMENT, 3);
}

bool dom_is_goal(const string &value) {
    return in_list(value, GOALS, 4);
}

i64 dom_plan_target(i64 minutes, i64 readiness) {
    return (minutes * (readiness + 20)) / 10;
}

Athlete dom_build_athlete(const string &id, const string &sport,
                          const string &equipment) {
    Athlete athlete;
    athlete.id = id;
    athlete.sport = sport;
    athlete.equipment = equipment;
    return athlete;
}

static int base_sets(const string &goal) {
    if (goal == "ENDURANCE") return 3;
    if (goal == "SPEED") return 4;
    if (goal == "STRENGTH") return 5;
    return 2;
}

static int base_reps(const string &goal) {
    if (goal == "ENDURANCE") return 12;
    if (goal == "SPEED") return 8;
    if (goal == "STRENGTH") return 6;
    return 10;
}

Plan dom_build_plan(const string &planId, const string &athleteId,
                    const string &goal, i64 readiness, i64 minutes,
                    const string &equipment) {
    int level = equipment == "BASIC" ? 1 : equipment == "ADVANCED" ? 2 : 0;
    Plan plan;
    plan.id = planId;
    plan.athleteId = athleteId;
    plan.goal = goal;
    plan.sets = base_sets(goal) + level;
    plan.reps = base_reps(goal) + level * 2;
    plan.target = dom_plan_target(minutes, readiness);
    plan.status = "PENDING";
    return plan;
}
}
