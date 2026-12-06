#include "app.h"

void cmd_init(PlannerState *state, History *history,
              char words[][MAX_TOKEN], int count) {
    if (count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    int level = 0;
    int xp = 0;
    int points = 0;
    if (!parse_int(words[1], 1, 100, &level) ||
        !parse_int(words[2], 0, 1000000000, &xp) ||
        !parse_int(words[3], 0, 1000000000, &points)) {
        printf("ERR ARG\n");
        return;
    }
    state_reset(state, level, xp, points);
    history_clear(history);
    printf("OK INIT %d %d %d\n", level, xp, points);
}

void cmd_add(PlannerState *state, History *history,
             char words[][MAX_TOKEN], int count) {
    if (count != 7) {
        printf("ERR ARGS\n");
        return;
    }
    int id = 0;
    int cost = 0;
    int power = 0;
    int tier = 0;
    int req_level = 0;
    if (!parse_int(words[1], 1, 1000000, &id) ||
        !parse_int(words[3], 1, 100000, &cost) ||
        !parse_int(words[4], 0, 100000, &power)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(words[5], 1, 5, &tier) ||
        !parse_int(words[6], 1, 100, &req_level)) {
        printf("ERR ARG\n");
        return;
    }
    char name[32];
    if (!parse_name(words[2], name)) {
        printf("ERR NAME\n");
        return;
    }
    if (state_find(state, id) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    if (state->count >= MAX_SKILLS) {
        printf("ERR FULL\n");
        return;
    }
    history_record(history, state, ACTION_ADD);
    Skill skill;
    skill.id = id;
    strcpy(skill.name, name);
    skill.cost = cost;
    skill.power = power;
    skill.tier = tier;
    skill.req_level = req_level;
    skill.rank = 0;
    state_add(state, &skill);
    printf("OK ADD %d\n", id);
}

void cmd_plan(PlannerState *state, History *history,
              char words[][MAX_TOKEN], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int id = 0;
    int target = 0;
    if (!parse_int(words[1], 1, 1000000, &id) ||
        !parse_int(words[2], 0, MAX_RANK, &target)) {
        printf("ERR ARG\n");
        return;
    }
    Skill *skill = state_find(state, id);
    if (skill == NULL) {
        printf("ERR ID\n");
        return;
    }
    if (target == skill->rank) {
        printf("OK PLAN %d %d %d\n", id, target, state->skill_points);
        return;
    }
    if (target > skill->rank) {
        if (state->level < skill->req_level) {
            printf("ERR LEVEL\n");
            return;
        }
        int charge = (target - skill->rank) * skill->cost;
        if (charge > state->skill_points) {
            printf("ERR POINTS\n");
            return;
        }
        history_record(history, state, ACTION_PLAN);
        state->skill_points -= charge;
    } else {
        int refund = (skill->rank - target) * skill->cost;
        history_record(history, state, ACTION_PLAN);
        state->skill_points += refund;
    }
    skill->rank = target;
    printf("OK PLAN %d %d %d\n", id, target, state->skill_points);
}
