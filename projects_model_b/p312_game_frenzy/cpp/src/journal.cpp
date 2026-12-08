#include "common.hpp"

#include <utility>

namespace engine {

void Journal::clear() {
    frames_.clear();
}

void Journal::push(const Snapshot& snapshot) {
    frames_.push_back(snapshot);
}

std::size_t Journal::depth() const {
    return frames_.size();
}

bool Journal::undo(i64 amount, Snapshot& restored, std::string& error) {
    if (amount < 1) {
        error = "BAD_ARG";
        return false;
    }
    if (frames_.empty()) {
        error = "NO_HISTORY";
        return false;
    }
    if (amount > static_cast<i64>(frames_.size())) {
        error = "ROLLBACK_RANGE";
        return false;
    }
    Snapshot selected;
    for (i64 index = 0; index < amount; ++index) {
        selected = std::move(frames_.back());
        frames_.pop_back();
    }
    restored = std::move(selected);
    return true;
}

}  // namespace engine
