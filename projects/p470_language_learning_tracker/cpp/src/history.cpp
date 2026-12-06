#include "app.hpp"
using namespace std;

const size_t HISTORY_MAX = 200;

void restore(State &state, const State &snapshot) {
    state.goals = snapshot.goals;
    state.sessions = snapshot.sessions;
    state.words = snapshot.words;
}

void remember(History &history, const State &state, const string &action) {
    history.entries.push_back({state, action});
    if (history.entries.size() > HISTORY_MAX) {
        history.entries.erase(history.entries.begin());
    }
}

size_t history_depth(const History &history) {
    return history.entries.size();
}

string peek_action(const History &history) {
    if (history.entries.empty()) {
        return "";
    }
    return history.entries.back().action;
}

bool undo(History &history, State &state, string &action) {
    if (history.entries.empty()) {
        return false;
    }
    Snapshot entry = history.entries.back();
    history.entries.pop_back();
    restore(state, entry.state);
    action = entry.action;
    return true;
}
