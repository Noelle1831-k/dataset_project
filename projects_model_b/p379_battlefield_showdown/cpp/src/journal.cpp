#include "common.hpp"

namespace engine {

Journal::Journal(size_t cap) : cap_(cap) {}

void Journal::capture(const Registry &registry, const string &label) {
    entries_.push_back({label, registry.export_state()});
    while (entries_.size() > cap_) {
        entries_.pop_front();
    }
}

size_t Journal::count() const {
    return entries_.size();
}

bool Journal::replay(i64 steps, Snapshot &snapshot) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        return false;
    }
    size_t index = entries_.size() - static_cast<size_t>(steps);
    snapshot = entries_[index].second;
    while (entries_.size() > index) {
        entries_.pop_back();
    }
    return true;
}

string Journal::latest_label() const {
    if (entries_.empty()) {
        return "-";
    }
    return entries_.back().first;
}

}  // namespace engine
