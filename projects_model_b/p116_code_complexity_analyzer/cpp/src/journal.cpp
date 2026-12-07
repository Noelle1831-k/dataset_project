#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &kind, const Record &before, const Record &after,
                     bool has_before, bool has_after) {
    Entry entry;
    entry.kind = kind;
    entry.before = before;
    entry.after = after;
    entry.has_before = has_before;
    entry.has_after = has_after;
    entries_.push_back(entry);
    if (entries_.size() > limit_) {
        entries_.erase(entries_.begin());
    }
}

size_t Journal::depth() const {
    return entries_.size();
}

Status Journal::rollback(Registry &registry, int steps, int &applied) {
    applied = 0;
    if (entries_.empty()) {
        return Status::Empty;
    }
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        return Status::Range;
    }
    for (int step = 0; step < steps; ++step) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "REGISTER") {
            registry.discard(entry.after.ident);
        } else if (entry.has_before) {
            registry.put(entry.before);
        }
    }
    applied = steps;
    return Status::Ok;
}
