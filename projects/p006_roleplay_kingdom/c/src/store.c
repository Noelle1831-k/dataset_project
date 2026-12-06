#include "app.h"

void reset_state(State *state, long long gold, long long food,
                 long long wood, long long stone) {
    state->initialized = true;
    state->gold = gold;
    state->food = food;
    state->wood = wood;
    state->stone = stone;
    state->turn = 0;
    state->army = 0;
    state->wins = 0;
    state->territories = 0;
    state->count = 0;
}

int structure_count(const State *state) {
    return state->count;
}

long long total_cost(const Structure *structure) {
    return structure->gold_cost + structure->wood_cost + structure->stone_cost;
}

Structure *find_structure(State *state, const char *sid) {
    for (int index = 0; index < state->count; index += 1) {
        if (strcmp(state->items[index].sid, sid) == 0) {
            return &state->items[index];
        }
    }
    return NULL;
}

const Structure *find_structure_const(const State *state, const char *sid) {
    for (int index = 0; index < state->count; index += 1) {
        if (strcmp(state->items[index].sid, sid) == 0) {
            return &state->items[index];
        }
    }
    return NULL;
}

bool has_structure(const State *state, const char *sid) {
    return find_structure_const(state, sid) != NULL;
}

bool insert_structure(State *state, const Structure *structure) {
    if (state->count >= MAX_STRUCTURES) {
        return false;
    }
    state->items[state->count] = *structure;
    state->count += 1;
    return true;
}

bool at_capacity(const State *state) {
    return state->count >= MAX_STRUCTURES;
}

long long prestige(const State *state) {
    long long total = state->wins * 100;
    total += state->territories * 50;
    total += (long long)state->count * 10;
    return total;
}

void ordered_ids(const State *state, char ids[][SID_MAX + 1], int *count_out) {
    int count = state->count;
    for (int index = 0; index < count; index += 1) {
        strcpy(ids[index], state->items[index].sid);
    }
    for (int index = 1; index < count; index += 1) {
        char key[SID_MAX + 1];
        strcpy(key, ids[index]);
        int position = index - 1;
        while (position >= 0 && strcmp(ids[position], key) > 0) {
            strcpy(ids[position + 1], ids[position]);
            position -= 1;
        }
        strcpy(ids[position + 1], key);
    }
    *count_out = count;
}
