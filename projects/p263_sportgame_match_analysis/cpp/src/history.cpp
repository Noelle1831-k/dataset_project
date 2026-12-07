#include "app.hpp"

History::History() {
    entries_.reserve(16);
}

void History::push(const HistoryEntry &entry) {
    entries_.push_back(entry);
}

bool History::has_entries() const {
    return !entries_.empty();
}

bool History::pop(HistoryEntry &out) {
    if (!has_entries()) {
        return false;
    }
    out = entries_.back();
    entries_.pop_back();
    return true;
}

std::size_t History::size() const {
    return entries_.size();
}
