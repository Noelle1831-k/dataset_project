#include "app.hpp"

using namespace std;

void historyPush(State &state) {
    Snapshot snap;
    snap.cw = state.cw;
    snap.ch = state.ch;
    snap.items = cloneItems(state);
    state.hist.push_back(snap);
    if (static_cast<int>(state.hist.size()) > MAX_HISTORY) {
        state.hist.erase(state.hist.begin());
    }
}

int historyDepth(const State &state) {
    return static_cast<int>(state.hist.size());
}

bool historyUndo(State &state, int steps) {
    int size = static_cast<int>(state.hist.size());
    if (steps < 1 || steps > size) {
        return false;
    }
    int keep = size - steps;
    Snapshot snap = state.hist[keep];
    state.hist.erase(state.hist.begin() + keep, state.hist.end());
    state.cw = snap.cw;
    state.ch = snap.ch;
    restoreItems(state, snap.items);
    return true;
}

vector<string> historyHandle(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {1, 2})) {
        return {"ERR E_SYNTAX"};
    }
    if (!state.ready) {
        return {"ERR E_STATE"};
    }
    int steps = 1;
    if (tokens.size() == 2) {
        int value = 0;
        if (!toInt(tokens[1], value)) {
            return {"ERR E_ARG"};
        }
        if (!inRange(value, 1, MAX_HISTORY)) {
            return {"ERR E_ARG"};
        }
        steps = value;
    }
    if (!historyUndo(state, steps)) {
        return {"ERR E_UNDO"};
    }
    return {"OK UNDO " + to_string(steps) + " " + to_string(historyDepth(state))};
}
