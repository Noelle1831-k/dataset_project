#include "app.hpp"

static std::vector<State> historyStack;

void recordState(const State &state) {
    if (static_cast<int>(historyStack.size()) >= MAX_HISTORY) {
        historyStack.erase(historyStack.begin());
    }
    historyStack.push_back(cloneState(state));
}

int historyDepth() {
    return static_cast<int>(historyStack.size());
}

std::string undoCommand(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    bool ok = false;
    int count = parseUint(tokens[1], 1, MAX_HISTORY, ok);
    if (!ok) {
        return "ERR RANGE";
    }
    if (historyStack.empty()) {
        return "ERR UNDO_EMPTY";
    }
    int done = 0;
    while (done < count && !historyStack.empty()) {
        State snapshot = historyStack.back();
        historyStack.pop_back();
        restoreState(state, snapshot);
        done += 1;
    }
    return "UNDONE " + std::to_string(done) + " " + std::to_string(historyStack.size());
}
