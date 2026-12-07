#include "app.hpp"

History::History() {
    actions.reserve(32);
}

void History::record(const std::string &kind, const Threat &snapshot) {
    Action action;
    action.kind = kind;
    action.snapshot = snapshot;
    actions.push_back(action);
}

bool History::empty() const {
    return actions.empty();
}

std::size_t History::size() const {
    return actions.size();
}

const Action *History::peek() const {
    if (actions.empty()) {
        return nullptr;
    }
    return &actions.back();
}

std::string History::undo(Store &store) {
    if (actions.empty()) {
        return "";
    }
    Action action = actions.back();
    actions.pop_back();
    std::string id = action.snapshot.id;
    if (action.kind == "ADD") {
        Threat discarded;
        store.remove(id, discarded);
    } else if (action.kind == "UPDATE") {
        store.replace(id, make_threat(action.snapshot.id, action.snapshot.severity,
                                      action.snapshot.confidence, action.snapshot.source,
                                      action.snapshot.status));
    } else if (action.kind == "TRIAGE") {
        Threat *current = store.find(id);
        if (current != nullptr) {
            current->status = action.snapshot.status;
        }
    } else if (action.kind == "REMOVE") {
        if (store.full()) {
            actions.push_back(action);
            return "";
        }
        store.insert(make_threat(action.snapshot.id, action.snapshot.severity,
                                 action.snapshot.confidence, action.snapshot.source,
                                 action.snapshot.status));
    }
    return id;
}

void History::clear() {
    actions.clear();
}
