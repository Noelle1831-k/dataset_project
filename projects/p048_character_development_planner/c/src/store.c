#include "app.h"

void state_init(PlannerState *state) {
    state->level = 1;
    state->xp = 0;
    state->skill_points = 0;
    state->count = 0;
}

void state_reset(PlannerState *state, int level, int xp, int points) {
    state->level = level;
    state->xp = xp;
    state->skill_points = points;
    state->count = 0;
}

Skill *state_find(PlannerState *state, int id) {
    for (int index = 0; index < state->count; index += 1) {
        if (state->skills[index].id == id) {
            return &state->skills[index];
        }
    }
    return NULL;
}

bool state_add(PlannerState *state, const Skill *skill) {
    if (state->count >= MAX_SKILLS) {
        return false;
    }
    state->skills[state->count] = *skill;
    state->count += 1;
    return true;
}

int skill_score(const Skill *skill) {
    if (skill->rank <= 0) {
        return 0;
    }
    return skill->power * skill->rank +
           (skill->tier - 1) * 10 * skill->rank;
}
