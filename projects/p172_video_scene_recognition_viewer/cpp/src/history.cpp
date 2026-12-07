#include "app.hpp"

#include <string>

void remember(Store &store) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(store.snapshot());
}

void clearHistory(Store &store) {
    store.history.clear();
}

std::vector<std::string> handleUndo(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    long long value = 0;
    if (!parseInteger(args[0], 1, MAX_HISTORY, value)) {
        return {"ERR ARG"};
    }
    if (store.history.empty()) {
        return {"ERR UNDO"};
    }
    int applied = 0;
    while (applied < static_cast<int>(value) && !store.history.empty()) {
        Snapshot snap = store.history.back();
        store.history.pop_back();
        store.restore(snap);
        applied += 1;
    }
    return {"OK UNDO " + std::to_string(applied)};
}
