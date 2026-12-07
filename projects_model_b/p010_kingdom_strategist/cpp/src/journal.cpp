#include "common.hpp"

namespace engine {

void Journal::record(const std::string& action, Snapshot snapshot) {
    Entry entry;
    entry.action = action;
    entry.state = std::move(snapshot);
    entries_.push_back(std::move(entry));
}

std::size_t Journal::count() const {
    return entries_.size();
}

Status Journal::undo(i64 steps, Snapshot& result) {
    if (steps <= 0 || static_cast<std::size_t>(steps) > entries_.size()) {
        return Status::Empty;
    }
    const std::size_t mark = entries_.size() - static_cast<std::size_t>(steps);
    result = entries_[mark].state;
    entries_.resize(mark);
    return Status::Ok;
}

std::vector<std::string> Journal::labels() const {
    std::vector<std::string> names;
    names.reserve(entries_.size());
    for (const Entry& entry : entries_) {
        names.push_back(entry.action);
    }
    return names;
}

}  // namespace engine
