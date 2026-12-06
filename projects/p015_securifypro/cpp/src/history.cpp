#include "app.hpp"

void History::record(const std::string &kind, int record_id, const Record *before,
                     const Record *after) {
    Snapshot snapshot;
    snapshot.kind = kind;
    snapshot.id = record_id;
    if (before != nullptr) {
        snapshot.before = *before;
        snapshot.has_before = true;
    }
    if (after != nullptr) {
        snapshot.after = *after;
        snapshot.has_after = true;
    }
    stack.push_back(snapshot);
}

bool History::pop(Snapshot &out) {
    if (stack.empty()) {
        return false;
    }
    out = stack.back();
    stack.pop_back();
    return true;
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

bool History::empty() const {
    return stack.empty();
}
