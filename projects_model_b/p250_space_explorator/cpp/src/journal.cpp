#include "common.hpp"

namespace engine {

Journal::Journal() : entries_() {}

void Journal::record(const std::string &action, const std::string &id,
                     const Body *before, const Body *after) {
    Entry entry;
    entry.action = action;
    entry.id = id;
    if (before != nullptr) {
        entry.has_before = true;
        entry.before = *before;
    }
    if (after != nullptr) {
        entry.has_after = true;
        entry.after = *after;
    }
    entries_.push_back(entry);
}

i64 Journal::revisions() const {
    return static_cast<i64>(entries_.size());
}

i64 Journal::revisions_for(const std::string &id) const {
    i64 total = 0;
    for (std::size_t i = 0; i < entries_.size(); ++i) {
        if (entries_[i].id == id) {
            total += 1;
        }
    }
    return total;
}

bool Journal::rollback(Registry &registry, i64 steps, i64 &remaining) {
    if (entries_.empty()) {
        return false;
    }
    i64 undone = 0;
    while (undone < steps && !entries_.empty()) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (!entry.has_before) {
            Body discarded;
            registry.remove(entry.id, discarded);
        } else {
            registry.replace(entry.before);
        }
        undone += 1;
    }
    remaining = static_cast<i64>(entries_.size());
    return true;
}

}  // namespace engine
