#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

void record(RaceState &state, const string &label) {
    capture(state, label);
}

bool discard(RaceState &state) {
    if (!state.undo.empty()) {
        state.undo.pop_back();
        return true;
    }
    return false;
}

int undo_depth(const RaceState &state) {
    return static_cast<int>(state.undo.size());
}

Lines apply_undo(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 0)) {
        return {"ERR ARGS"};
    }
    string label = restore(state);
    if (label.empty()) {
        return {"ERR UNDO"};
    }
    return {"OK UNDO " + label};
}

string replay_label(const RaceState &state, int index) {
    if (index < 0 || index >= static_cast<int>(state.undo.size())) {
        return "-";
    }
    return state.undo[index].label;
}
