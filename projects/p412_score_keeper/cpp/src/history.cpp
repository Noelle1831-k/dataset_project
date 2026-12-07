#include "app.hpp"

bool parseCount(const std::vector<std::string> &args, int &out) {
    if (args.empty()) {
        out = 1;
        return true;
    }
    if (args.size() > 1) {
        return false;
    }
    long long value = 0;
    if (!parseInteger(args[0], value)) {
        return false;
    }
    if (value < 1 || value > 1000) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

std::vector<std::string> handleUndo(State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    int count = 0;
    if (!parseCount(args, count)) {
        if (args.size() > 1) {
            lines.push_back("ERR UNDO_ARGS");
        } else {
            lines.push_back("ERR UNDO_RANGE");
        }
        return lines;
    }
    int removed = undoEvents(state, count);
    int remaining = static_cast<int>(state.events.size());
    lines.push_back("OK UNDO n=" + std::to_string(removed) + " left=" + std::to_string(remaining));
    return lines;
}
