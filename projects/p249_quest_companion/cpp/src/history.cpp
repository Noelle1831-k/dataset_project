#include "app.hpp"

namespace qc {

void recordAction(State &state, const std::string &kind, int questId, int index) {
    Action action;
    action.kind = kind;
    action.id = questId;
    action.index = index;
    state.history.push_back(action);
    if (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

bool undoAction(State &state, Action &entry) {
    if (state.history.empty()) {
        return false;
    }
    entry = state.history.back();
    state.history.pop_back();
    Quest *quest = findQuest(state, entry.id);
    if (entry.kind == "QUEST") {
        removeQuest(state, entry.id);
    } else if (entry.kind == "OBJ") {
        if (quest != nullptr) {
            removeObjective(*quest);
        }
    } else if (entry.kind == "DO") {
        Objective *objective = findObjective(*quest, entry.index);
        if (objective != nullptr) {
            objective->done = false;
        }
    }
    return true;
}

}
