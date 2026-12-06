#include "app.hpp"

void history_record(vector<State> &hist, const State &state) {
    hist.push_back(state);
    while ((int)hist.size() > MAX_HISTORY) {
        hist.erase(hist.begin());
    }
}

int history_depth(const vector<State> &hist) {
    return (int)hist.size();
}

string history_undo(vector<State> &hist, State &state) {
    if (hist.empty()) {
        return fail("EMPTY");
    }
    state = hist.back();
    hist.pop_back();
    return "OK UNDO " + to_string(state.tick);
}

void history_clear(vector<State> &hist) {
    while (!hist.empty()) {
        hist.pop_back();
    }
}

bool history_peek_tick(const vector<State> &hist, int &out) {
    if (hist.empty()) {
        return false;
    }
    out = hist.back().tick;
    return true;
}
