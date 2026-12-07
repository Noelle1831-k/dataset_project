#include "app.hpp"

static int history_depth(Store &store) {
    if (!store.active) {
        return 0;
    }
    int depth = static_cast<int>(store.history.size());
    if (depth > 999) {
        depth = 999;
    }
    return depth;
}

static bool can_undo(Store &store) {
    if (!store.active) {
        return false;
    }
    return !store.history.empty();
}

std::string undo(Store &store, const std::vector<std::string> &args) {
    if (!store.active) {
        return "ERR UNINIT";
    }
    if (!args.empty()) {
        return "ERR ARG";
    }
    int depth = history_depth(store);
    if (depth < 1 || !can_undo(store)) {
        return "ERR UNDO_EMPTY";
    }
    bool restored = store.restore();
    if (!restored) {
        return "ERR UNDO_EMPTY";
    }
    return "OK UNDO " + std::to_string(store.turn);
}
