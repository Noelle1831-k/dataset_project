#include "app.h"

static bool matches(const Skill *skill, int tier, int max_cost) {
    if (tier != 0 && skill->tier != tier) {
        return false;
    }
    return skill->cost <= max_cost;
}

void cmd_list(const PlannerState *state,
              char words[][MAX_TOKEN], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int tier = 0;
    int max_cost = 0;
    if (!parse_int(words[1], 0, 5, &tier) ||
        !parse_int(words[2], 0, 100000, &max_cost)) {
        printf("ERR ARG\n");
        return;
    }
    int picks[MAX_SKILLS];
    int found = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (!matches(&state->skills[index], tier, max_cost)) {
            continue;
        }
        int pos = found;
        while (pos > 0 &&
               state->skills[picks[pos - 1]].id > state->skills[index].id) {
            picks[pos] = picks[pos - 1];
            pos -= 1;
        }
        picks[pos] = index;
        found += 1;
    }
    printf("LIST %d\n", found);
    for (int index = 0; index < found; index += 1) {
        const Skill *skill = &state->skills[picks[index]];
        printf("SKILL %d %s %d %d %d %d %d %d\n", skill->id, skill->name,
               skill->rank, skill->cost, skill->power, skill->tier,
               skill->req_level, skill_score(skill));
    }
}
