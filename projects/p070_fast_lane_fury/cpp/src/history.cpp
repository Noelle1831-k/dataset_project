#include "app.hpp"

using namespace std;

void push_snapshot(vector<State> &history, const State &state) {
    history.push_back(clone_state(state));
    while (static_cast<int>(history.size()) > kMaxDepth) {
        history.erase(history.begin());
    }
}

bool pop_snapshot(vector<State> &history, State &out) {
    if (history.empty()) {
        return false;
    }
    out = history.back();
    history.pop_back();
    return true;
}

bool rewind(vector<State> &history, State &state) {
    State snapshot;
    if (!pop_snapshot(history, snapshot)) {
        return false;
    }
    state.cars = snapshot.cars;
    state.results = snapshot.results;
    state.seq = snapshot.seq;
    return true;
}

int history_depth(const vector<State> &history) {
    return static_cast<int>(history.size());
}
