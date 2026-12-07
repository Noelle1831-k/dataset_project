#include "app.hpp"

using namespace std;

void take_snapshot(State &state) {
    HistoryEntry entry;
    entry.size = state.size;
    entry.score = state.score;
    entry.steps = state.steps;
    entry.seq_pos = state.seq_pos;
    entry.active = state.active;
    entry.lb_len = static_cast<int>(state.leaderboard.size());
    int index = 0;
    for (int r = 0; r < state.size; ++r) {
        for (int c = 0; c < state.size; ++c) {
            entry.cells[index] = state.grid[r][c];
            index += 1;
        }
    }
    state.history.push_back(entry);
    if (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

void restore(State &state, const HistoryEntry &entry) {
    int index = 0;
    for (int r = 0; r < entry.size; ++r) {
        for (int c = 0; c < entry.size; ++c) {
            state.grid[r][c] = entry.cells[index];
            index += 1;
        }
    }
    state.score = entry.score;
    state.steps = entry.steps;
    state.seq_pos = entry.seq_pos;
    state.active = entry.active;
    while (static_cast<int>(state.leaderboard.size()) > entry.lb_len) {
        state.leaderboard.pop_back();
    }
}

vector<string> cmd_undo(State &state, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    if (state.history.empty()) {
        return {"ERR NO_HISTORY"};
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    restore(state, entry);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "UNDO score=%d steps=%d", state.score, state.steps);
    return {string(buffer)};
}
