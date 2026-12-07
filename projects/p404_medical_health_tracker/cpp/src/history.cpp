#include "app.hpp"

namespace app {

void pushHistory(State &state, const Action &action) {
    state.history.push_back(action);
    if (state.history.size() > 8000) {
        state.history.erase(state.history.begin());
    }
}

std::string cmdUndo(State &state, long long count) {
    if (count < 1LL) {
        return "ERR ARG";
    }
    if (state.history.empty()) {
        return "ERR HISTORY";
    }
    long long done = 0;
    while (done < count && !state.history.empty()) {
        Action action = state.history.back();
        state.history.pop_back();
        if (action.kind == "add") {
            state.remove(action.id);
        } else if (action.kind == "update") {
            Record *record = state.get(action.id);
            if (record != nullptr) {
                if (action.field == "steps") {
                    record->steps = action.oldValue;
                } else if (action.field == "sleep") {
                    record->sleep = action.oldValue;
                } else if (action.field == "calories") {
                    record->calories = action.oldValue;
                } else {
                    record->stress = action.oldValue;
                }
            }
        } else if (action.kind == "del") {
            state.put(action.saved);
        }
        done += 1;
    }
    return "OK UNDO " + std::to_string(done);
}

}
