#include "app.h"

#define UNIT_GOLD 5
#define UNIT_FOOD 2
#define UNIT_POWER 2
#define RAID_TRIBUTE 10
#define RAID_PROVISION 5
#define RAID_DEFENCE 2
#define ARMY_LIMIT 500000
#define BASE_TAX_GOLD 10
#define BASE_HARVEST_FOOD 5

void do_init(State *state, char tokens[][TOKEN_MAX], int nargs, char *out) {
    if (nargs != 4) {
        strcpy(out, "ERR ARGS");
        return;
    }
    long long values[4];
    for (int index = 0; index < 4; index += 1) {
        const char *code = parse_int_code(tokens[index], 0, 1000000, &values[index]);
        if (code[0] != '\0') {
            strcpy(out, code);
            return;
        }
    }
    reset_state(state, values[0], values[1], values[2], values[3]);
    snprintf(out, OUT_MAX, "OK INIT %lld %lld %lld %lld",
             values[0], values[1], values[2], values[3]);
}

void do_build(State *state, char tokens[][TOKEN_MAX], int nargs, char *out) {
    if (nargs != 6) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (!valid_id(tokens[0])) {
        strcpy(out, "ERR BAD_ID");
        return;
    }
    if (!valid_kind(tokens[1])) {
        strcpy(out, "ERR UNKNOWN_KIND");
        return;
    }
    long long costs[4];
    for (int index = 2; index < 6; index += 1) {
        long long low = index < 5 ? 0 : 1;
        long long high = index < 5 ? 100000 : 10000;
        const char *code = parse_int_code(tokens[index], low, high, &costs[index - 2]);
        if (code[0] != '\0') {
            strcpy(out, code);
            return;
        }
    }
    if (has_structure(state, tokens[0])) {
        strcpy(out, "ERR DUP_ID");
        return;
    }
    if (at_capacity(state)) {
        strcpy(out, "ERR CAPACITY");
        return;
    }
    long long gold_cost = costs[0];
    long long wood_cost = costs[1];
    long long stone_cost = costs[2];
    long long income = costs[3];
    if (state->gold < gold_cost || state->wood < wood_cost || state->stone < stone_cost) {
        strcpy(out, "ERR INSUFFICIENT_RESOURCES");
        return;
    }
    state->gold -= gold_cost;
    state->wood -= wood_cost;
    state->stone -= stone_cost;
    Structure structure;
    memset(&structure, 0, sizeof(structure));
    strcpy(structure.sid, tokens[0]);
    strcpy(structure.kind, tokens[1]);
    structure.gold_cost = gold_cost;
    structure.wood_cost = wood_cost;
    structure.stone_cost = stone_cost;
    structure.income = income;
    structure.build_turn = state->turn;
    insert_structure(state, &structure);
    Structure *live = find_structure(state, structure.sid);
    long long score = income * 100 + total_cost(live) * 10 - (state->turn - live->build_turn);
    snprintf(out, OUT_MAX, "OK BUILD %s %s %lld", tokens[0], tokens[1], score);
}

void do_recruit(State *state, char tokens[][TOKEN_MAX], int nargs, char *out) {
    if (nargs != 1) {
        strcpy(out, "ERR ARGS");
        return;
    }
    long long units = 0;
    const char *code = parse_int_code(tokens[0], 1, 100000, &units);
    if (code[0] != '\0') {
        strcpy(out, code);
        return;
    }
    if (state->army + units > ARMY_LIMIT) {
        strcpy(out, "ERR CAPACITY");
        return;
    }
    long long gold_cost = units * UNIT_GOLD;
    long long food_cost = units * UNIT_FOOD;
    if (state->gold < gold_cost || state->food < food_cost) {
        strcpy(out, "ERR INSUFFICIENT_RESOURCES");
        return;
    }
    state->gold -= gold_cost;
    state->food -= food_cost;
    state->army += units;
    snprintf(out, OUT_MAX, "OK RECRUIT %lld %lld", units, state->army);
}

void do_raid(State *state, char tokens[][TOKEN_MAX], int nargs, char *out) {
    if (nargs != 2) {
        strcpy(out, "ERR ARGS");
        return;
    }
    long long target = 0;
    const char *code = parse_int_code(tokens[0], 0, 1000000, &target);
    if (code[0] != '\0') {
        strcpy(out, code);
        return;
    }
    long long units = 0;
    code = parse_int_code(tokens[1], 1, 100000, &units);
    if (code[0] != '\0') {
        strcpy(out, code);
        return;
    }
    if (state->army == 0) {
        strcpy(out, "ERR NO_ARMY");
        return;
    }
    if (units > state->army) {
        strcpy(out, "ERR INSUFFICIENT_ARMY");
        return;
    }
    long long attack = units * UNIT_POWER;
    if (attack >= target) {
        long long losses = target / 4;
        if (losses > state->army) {
            losses = state->army;
        }
        state->army -= losses;
        state->gold += target * RAID_TRIBUTE;
        state->food += target * RAID_PROVISION;
        state->wins += 1;
        state->territories += 1;
        snprintf(out, OUT_MAX, "OK RAID WIN %lld %lld %lld %lld %lld",
                 state->gold, state->food, state->army, state->wins, state->territories);
        return;
    }
    state->army -= units;
    long long tribute = target * RAID_DEFENCE;
    state->gold = state->gold > tribute ? state->gold - tribute : 0;
    snprintf(out, OUT_MAX, "OK RAID LOSE %lld %lld %lld %lld",
             state->gold, state->army, state->wins, state->territories);
}

void apply_income(State *state, const Structure *structure) {
    if (strcmp(structure->kind, "FARM") == 0) {
        state->food += structure->income;
    } else if (strcmp(structure->kind, "MINE") == 0) {
        state->gold += structure->income;
    } else if (strcmp(structure->kind, "LUMBER") == 0) {
        state->wood += structure->income;
    } else {
        state->stone += structure->income;
    }
}

void do_tick(State *state, char tokens[][TOKEN_MAX], int nargs, char *out) {
    if (nargs != 1) {
        strcpy(out, "ERR ARGS");
        return;
    }
    long long ticks = 0;
    const char *code = parse_int_code(tokens[0], 1, 1000, &ticks);
    if (code[0] != '\0') {
        strcpy(out, code);
        return;
    }
    long long target_turn = state->turn + ticks;
    while (state->turn < target_turn) {
        state->turn += 1;
        state->gold += BASE_TAX_GOLD;
        state->food += BASE_HARVEST_FOOD;
        for (int index = 0; index < state->count; index += 1) {
            apply_income(state, &state->items[index]);
        }
        long long upkeep = state->army / 2;
        if (state->food >= upkeep) {
            state->food -= upkeep;
        } else {
            long long shortage = upkeep - state->food;
            state->food = 0;
            if (shortage > state->army) {
                shortage = state->army;
            }
            state->army -= shortage;
        }
    }
    snprintf(out, OUT_MAX, "OK TICK %lld %lld %lld %lld %lld %lld",
             state->turn, state->gold, state->food, state->wood, state->stone, state->army);
}
