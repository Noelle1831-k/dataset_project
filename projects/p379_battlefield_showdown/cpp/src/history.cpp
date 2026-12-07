#include "app.hpp"

History::History() {
    this->limit = 256;
}

void History::record(Arena &arena) {
    this->stack.push_back(takeSnapshot(arena));
    if (static_cast<int>(this->stack.size()) > this->limit) {
        this->stack.erase(this->stack.begin());
    }
}

int History::depth() const {
    return static_cast<int>(this->stack.size());
}

void History::clear() {
    this->stack.clear();
}

int History::undo(Arena &arena, int count) {
    if (this->stack.empty()) {
        return -1;
    }
    int restored = 0;
    Snapshot chosen;
    bool hasChosen = false;
    while (restored < count && !this->stack.empty()) {
        chosen = this->stack.back();
        hasChosen = true;
        this->stack.pop_back();
        restored += 1;
    }
    if (hasChosen) {
        applySnapshot(arena, chosen);
    }
    return restored;
}

std::vector<std::string> cmdUndo(Arena &arena, History &history,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!arena.initialized) {
        out.push_back("ERR NO_STATE");
        return out;
    }
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int count = 0;
    if (!parseRanged(tokens[1], 1, 256, count)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (history.depth() == 0) {
        out.push_back("ERR NO_HISTORY");
        return out;
    }
    int restored = history.undo(arena, count);
    out.push_back("OK UNDO " + std::to_string(count) + " " + std::to_string(restored));
    return out;
}
