#include "app.h"

static bool better(const Skill *left, const Skill *right) {
    int left_score = skill_score(left);
    int right_score = skill_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return left->id < right->id;
}

void cmd_top(const PlannerState *state,
             char words[][MAX_TOKEN], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    if (!parse_int(words[1], 0, 200, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    int picks[MAX_SKILLS];
    int learned = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (state->skills[index].rank <= 0) {
            continue;
        }
        int pos = learned;
        while (pos > 0 &&
               better(&state->skills[index], &state->skills[picks[pos - 1]])) {
            picks[pos] = picks[pos - 1];
            pos -= 1;
        }
        picks[pos] = index;
        learned += 1;
    }
    int shown = learned < limit ? learned : limit;
    printf("TOP %d\n", shown);
    for (int pos = 0; pos < shown; pos += 1) {
        const Skill *skill = &state->skills[picks[pos]];
        printf("RANK %d %d %s %d %d\n", pos + 1, skill->id, skill->name,
               skill->rank, skill_score(skill));
    }
}
