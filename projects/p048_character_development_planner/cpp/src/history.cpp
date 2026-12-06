#include "app.hpp"

HistoryEntry::HistoryEntry(const std::string &action,
                           const PlannerState &state)
    : label(action), snapshot(state) {
}

void History::clear() {
    entries_.clear();
}

void History::record(const PlannerState &state, const std::string &label) {
    if (static_cast<int>(entries_.size()) >= kMaxHistory) {
        entries_.erase(entries_.begin());
    }
    entries_.push_back(HistoryEntry(label, state.clone()));
}

std::string History::undo(PlannerState &state) {
    if (entries_.empty()) {
        return "";
    }
    HistoryEntry entry = entries_.back();
    entries_.pop_back();
    state.restore(entry.snapshot);
    return entry.label;
}

std::size_t History::size() const {
    return entries_.size();
}
