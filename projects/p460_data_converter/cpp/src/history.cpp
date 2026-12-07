#include "app.hpp"

void pushHistory(Store &state) {
    std::map<std::string, Dataset> snap;
    for (std::map<std::string, Dataset>::iterator it = state.datasets.begin(); it != state.datasets.end(); ++it) {
        snap[it->first] = cloneDs(it->second);
    }
    state.history.push_back(snap);
    if (state.history.size() > static_cast<std::size_t>(MAX_HISTORY)) {
        state.history.erase(state.history.begin());
    }
}

std::string cmdUndo(Store &state, const std::vector<std::string> &args) {
    if (args.size() > 1) {
        return "ERR SYNTAX";
    }
    int steps = 1;
    if (!args.empty() && !parseK(args[0], &steps)) {
        return "ERR BAD_ARG";
    }
    if (steps == 0) {
        return "OK UNDO 0 " + std::to_string(state.history.size());
    }
    if (state.history.empty()) {
        return "ERR NO_HISTORY";
    }
    int applied = steps;
    if (static_cast<std::size_t>(applied) > state.history.size()) {
        applied = static_cast<int>(state.history.size());
    }
    for (int step = 0; step < applied; step += 1) {
        state.datasets = state.history.back();
        state.history.pop_back();
    }
    return "OK UNDO " + std::to_string(applied) + " " + std::to_string(state.history.size());
}
