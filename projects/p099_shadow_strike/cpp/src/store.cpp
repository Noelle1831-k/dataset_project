#include "app.hpp"

using namespace std;

void storeInit(GameState &state) {
    state.targets.clear();
    state.score = 0;
    state.alert = 0;
    state.turn = 0;
    state.combo = 0;
}

int storeFind(const GameState &state, const string &id) {
    for (size_t i = 0; i < state.targets.size(); i += 1) {
        if (state.targets[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Target *storeGet(GameState &state, const string &id) {
    int index = storeFind(state, id);
    if (index < 0) {
        return nullptr;
    }
    return &state.targets[static_cast<size_t>(index)];
}

void storeAdd(GameState &state, const string &id, const string &zone, int difficulty, int value) {
    state.targets.push_back(Target(id, zone, difficulty, value));
}

void storeRemoveAt(GameState &state, int index) {
    if (index < 0 || index >= static_cast<int>(state.targets.size())) {
        return;
    }
    state.targets.erase(state.targets.begin() + index);
}

string statusName(const Target &target) {
    if (target.status == 0) {
        return "active";
    }
    return "down";
}
