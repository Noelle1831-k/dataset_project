#include "app.hpp"

using namespace std;

void historyBegin(State &state, const string &cmd, const string &arg) {
    Snapshot snapshot;
    snapshot.budget = state.budget;
    snapshot.tick = state.tick;
    snapshot.roster = cloneRoster(state);
    snapshot.matches = cloneMatches(state);
    snapshot.logLen = static_cast<int>(state.log.size());
    snapshot.cmd = cmd;
    snapshot.arg = arg;
    state.history.push_back(snapshot);
    if (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

void historyCommit(State &state) {
    if (state.history.empty()) {
        return;
    }
    Snapshot &snapshot = state.history.back();
    LogEntry entry;
    entry.seq = static_cast<int>(state.log.size()) + 1;
    entry.tick = state.tick;
    entry.cmd = snapshot.cmd;
    entry.arg = snapshot.arg;
    state.log.push_back(entry);
}

bool historyUndo(State &state, string &cmd, string &arg) {
    if (state.history.empty()) {
        return false;
    }
    Snapshot snapshot = state.history.back();
    state.history.pop_back();
    state.budget = snapshot.budget;
    state.tick = snapshot.tick;
    state.roster = snapshot.roster;
    state.matches = snapshot.matches;
    state.log.resize(static_cast<size_t>(snapshot.logLen));
    cmd = snapshot.cmd;
    arg = snapshot.arg;
    return true;
}

vector<string> logLines(const State &state) {
    vector<string> lines;
    for (size_t index = 0; index < state.log.size(); index += 1) {
        const LogEntry &entry = state.log[index];
        lines.push_back("LOG " + to_string(entry.seq) + " " + to_string(entry.tick) +
                        " " + entry.cmd + " " + entry.arg);
    }
    lines.push_back("END " + to_string(state.log.size()));
    return lines;
}
