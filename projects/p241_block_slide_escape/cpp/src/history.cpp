#include "app.hpp"

using namespace std;

void push_snapshot(State &state)
{
    state.history.push_back(snapshot_core(state));
}

int history_depth(const State &state)
{
    return static_cast<int>(state.history.size());
}

bool can_undo(const State &state, int count)
{
    return count >= 1 && count <= static_cast<int>(state.history.size());
}

bool undo(State &state, int count)
{
    int depth = static_cast<int>(state.history.size());
    if (count < 1 || count > depth) {
        return false;
    }
    CoreState target = state.history[depth - count];
    int keep = depth - count;
    while (static_cast<int>(state.history.size()) > keep) {
        state.history.pop_back();
    }
    restore_core(state, target);
    state.stats.undos += 1;
    return true;
}
