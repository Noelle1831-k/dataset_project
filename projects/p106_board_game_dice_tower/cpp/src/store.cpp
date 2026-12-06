#include "app.hpp"

using namespace std;

long long nextRng(State &state) {
    long long value = (state.rng * MULTIPLIER) % MODULUS;
    state.rng = value;
    return value;
}

State makeStore(int sides, int dice, int levels, long long seed) {
    State state;
    long long stream = seed % MODULUS;
    if (stream <= 0) {
        stream += MODULUS - 1;
    }
    state.sides = sides;
    state.dice = dice;
    state.levels = levels;
    state.seed = seed;
    state.rng = stream;
    state.nextId = 1;
    state.inited = false;
    return state;
}

Roll addRoll(State &state, const vector<int> &faces) {
    Roll roll;
    roll.id = state.nextId;
    roll.faces = faces;
    long long total = 0;
    for (size_t i = 0; i < faces.size(); i += 1) {
        total += faces[i];
    }
    roll.total = total;
    state.rolls.push_back(roll);
    state.nextId += 1;
    return roll;
}

Roll *findRoll(State &state, long long rollId) {
    size_t index = 0;
    while (index < state.rolls.size()) {
        if (state.rolls[index].id == rollId) {
            return &state.rolls[index];
        }
        index += 1;
    }
    return nullptr;
}

bool isFull(const State &state) {
    return static_cast<int>(state.rolls.size()) >= MAX_ROLLS;
}

void applyConfig(State &state, int sides, int dice, int levels) {
    state.sides = sides;
    state.dice = dice;
    state.levels = levels;
}
