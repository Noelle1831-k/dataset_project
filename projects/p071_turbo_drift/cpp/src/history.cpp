#include "app.hpp"

void recordDrift(Store &store, const Car &car) {
    Snapshot snapshot = makeSnapshot(store, car);
    pushSnapshot(store, snapshot);
}

int undoDepth(const Store &store) {
    return static_cast<int>(store.history.size());
}

std::string cmdUndo(const std::vector<std::string> &tokens, Store &store) {
    if (!store.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    int count = 0;
    if (!parseIntStrict(tokens[1], count)) {
        return "ERR ARG";
    }
    if (!inRange(count, 1, 100)) {
        return "ERR ARG";
    }
    int depth = undoDepth(store);
    if (count > depth) {
        return "ERR UNDO";
    }
    for (int step = 0; step < count; ++step) {
        Snapshot snapshot = store.history.back();
        store.history.pop_back();
        restoreSnapshot(store, snapshot);
    }
    return "OK UNDO n=" + std::to_string(count) + " seq=" + std::to_string(store.seq) +
           " pos=" + std::to_string(store.pos) + " score=" + std::to_string(store.score);
}
