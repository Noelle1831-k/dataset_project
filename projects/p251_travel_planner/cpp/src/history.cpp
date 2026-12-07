#include "app.hpp"

namespace tp {

static const size_t HISTORY_LIMIT = 100;

void record(Store &store, const std::string &op, const Leg *before, const Leg *after) {
    HistEntry entry;
    entry.op = op;
    entry.has_before = before != NULL;
    entry.has_after = after != NULL;
    if (before != NULL) {
        entry.before = *before;
    }
    if (after != NULL) {
        entry.after = *after;
    }
    store.history.push_back(entry);
    while (store.history.size() > HISTORY_LIMIT) {
        store.history.erase(store.history.begin());
    }
}

std::vector<std::string> cmdUndo(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (!args.empty()) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (store.history.empty()) {
        out.push_back("ERR NO_UNDO");
        return out;
    }
    HistEntry entry = store.history.back();
    store.history.pop_back();
    Leg live = entry.has_after ? entry.after : entry.before;
    if (entry.op == "ADD") {
        dropLeg(store, live.id);
    } else {
        putLeg(store, entry.before);
    }
    out.push_back("OK UNDO " + entry.op + " " + live.id);
    return out;
}

}  // namespace tp
