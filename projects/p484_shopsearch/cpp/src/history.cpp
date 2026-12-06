#include "app.hpp"

void record(State &state, const std::string &action, const std::string &id, const Product *snapshot) {
    Snapshot entry;
    entry.action = action;
    entry.id = id;
    entry.existed = snapshot != nullptr;
    if (snapshot != nullptr) {
        entry.product = cloneProduct(*snapshot);
    }
    state.history.push_back(entry);
}

bool undo(State &state, Snapshot &entry) {
    if (state.history.empty()) {
        return false;
    }
    entry = state.history.back();
    state.history.pop_back();
    if (!entry.existed) {
        dropProduct(state, entry.id);
    } else {
        putProduct(state, entry.id, cloneProduct(entry.product));
    }
    return true;
}
