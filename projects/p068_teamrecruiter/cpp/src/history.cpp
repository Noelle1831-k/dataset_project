#include "app.hpp"

using namespace std;

void recordAction(State &state, const string &action, const Player &player,
                  long long previousBudget, long long previousSkill) {
    Action entry;
    entry.action = action;
    entry.player = player;
    entry.budget = previousBudget;
    entry.skill = previousSkill;
    state.history.push_back(entry);
}

vector<string> handleUndo(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (parts.size() != 1) {
        return failure("BAD_ARGS");
    }
    if (state.history.empty()) {
        return failure("NO_HISTORY");
    }
    Action entry = state.history.back();
    state.history.pop_back();
    string action = entry.action;
    if (action == "ADD") {
        int index = findPlayerIndex(state, entry.player.id);
        if (index < 0) {
            return failure("STATE_ERROR");
        }
        removeAt(state, index);
        state.budget = entry.budget;
    } else if (action == "SIGN") {
        Player *current = findPlayer(state, entry.player.id);
        if (current == nullptr) {
            return failure("STATE_ERROR");
        }
        current->signedFlag = false;
        state.budget = entry.budget;
    } else if (action == "RELEASE") {
        if (findPlayer(state, entry.player.id) != nullptr) {
            return failure("STATE_ERROR");
        }
        Player restored = clonePlayer(entry.player);
        restored.signedFlag = true;
        if (!addPlayer(state, restored)) {
            return failure("STATE_ERROR");
        }
        state.budget = entry.budget;
    } else if (action == "TRAIN") {
        Player *current = findPlayer(state, entry.player.id);
        if (current == nullptr) {
            return failure("STATE_ERROR");
        }
        current->skill = entry.skill;
        state.budget = entry.budget;
    } else {
        return failure("STATE_ERROR");
    }
    return {"OK " + action};
}
