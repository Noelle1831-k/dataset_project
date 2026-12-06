#include "app.h"

long long next_rng(State *state) {
    long long value = (state->rng * MULTIPLIER) % MODULUS;
    state->rng = value;
    return value;
}

State make_store(int sides, int dice, int levels, long long seed) {
    State state;
    memset(&state, 0, sizeof(state));
    long long stream = seed % MODULUS;
    if (stream <= 0) {
        stream += MODULUS - 1;
    }
    state.sides = sides;
    state.dice = dice;
    state.levels = levels;
    state.seed = seed;
    state.rng = stream;
    state.next_id = 1;
    state.roll_count = 0;
    state.history_count = 0;
    state.inited = false;
    return state;
}

Roll *add_roll(State *state, const int *faces, int face_count) {
    if (state->roll_count >= MAX_ROLLS) {
        return NULL;
    }
    Roll *roll = &state->rolls[state->roll_count];
    roll->id = state->next_id;
    roll->face_count = face_count;
    long long total = 0;
    int i = 0;
    while (i < face_count) {
        roll->faces[i] = faces[i];
        total += faces[i];
        i += 1;
    }
    roll->total = total;
    state->roll_count += 1;
    state->next_id += 1;
    return roll;
}

Roll *find_roll(State *state, long long roll_id) {
    int index = 0;
    while (index < state->roll_count) {
        if (state->rolls[index].id == roll_id) {
            return &state->rolls[index];
        }
        index += 1;
    }
    return NULL;
}

bool is_full(const State *state) {
    return state->roll_count >= MAX_ROLLS;
}

void apply_config(State *state, int sides, int dice, int levels) {
    state->sides = sides;
    state->dice = dice;
    state->levels = levels;
}
