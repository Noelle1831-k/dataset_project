#include "app.hpp"

int History::depth() const {
    return static_cast<int>(stack.size());
}

int History::undo(Store &store, int steps) {
    int applied = 0;
    while (applied < steps && !stack.empty()) {
        Snapshot snap = stack.back();
        stack.pop_back();
        store.restore(snap);
        applied += 1;
    }
    return applied;
}

std::string undo_command(Store &store, History &hist,
                         const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    ll steps = 0;
    if (!parse_int(args[0], steps)) {
        return "ERR BAD_NUM";
    }
    if (steps < 1 || steps > 64) {
        return "ERR BAD_RANGE";
    }
    int applied = hist.undo(store, static_cast<int>(steps));
    if (applied == 0) {
        return "ERR NO_HISTORY";
    }
    return "OK UNDO " + std::to_string(applied);
}
