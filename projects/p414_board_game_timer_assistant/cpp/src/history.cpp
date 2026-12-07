#include "app.hpp"

History::History() {
    limit = 128;
}

void History::clear() {
    stack.clear();
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

void History::push(const std::string &label, const Snapshot &snapshot) {
    if (static_cast<int>(stack.size()) >= limit) {
        stack.erase(stack.begin());
    }
    HistoryEntry entry;
    entry.label = label;
    entry.snapshot = snapshot;
    stack.push_back(entry);
}

bool History::undo(GameState &state, std::string &label) {
    if (stack.empty()) {
        return false;
    }
    HistoryEntry entry = stack.back();
    stack.pop_back();
    state.restore(entry.snapshot);
    label = entry.label;
    return true;
}

std::string do_undo(GameState &state, History &history, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    std::string label;
    if (!history.undo(state, label)) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO " + label;
}
