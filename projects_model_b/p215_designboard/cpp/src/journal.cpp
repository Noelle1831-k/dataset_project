#include "common.hpp"

namespace engine {

void Journal::record(const Snapshot& snapshot) {
    entries_.push_back(snapshot);
}

Status Journal::rollback(int count, Snapshot& base, int& undone) {
    if (entries_.empty()) {
        return Status::Empty;
    }
    if (count < 1) {
        return Status::BadArg;
    }
    const int size = static_cast<int>(entries_.size());
    const int take = count < size ? count : size;
    base = entries_[entries_.size() - static_cast<std::size_t>(take)];
    entries_.erase(entries_.end() - take, entries_.end());
    undone = take;
    return Status::Ok;
}

std::size_t Journal::depth() const {
    return entries_.size();
}

void Journal::reset() {
    entries_.clear();
}

}  // namespace engine
