#include "common.hpp"

namespace engine {

using namespace std;

void Journal::clear() {
    entries_.clear();
}

size_t Journal::size() const {
    return entries_.size();
}

void Journal::record(const Snapshot &snapshot) {
    entries_.push_back(snapshot);
}

bool Journal::rollback(size_t steps, Snapshot &out) {
    if (steps == 0 || steps > entries_.size()) {
        return false;
    }
    size_t index = entries_.size() - steps;
    out = entries_[index];
    entries_.erase(entries_.begin() + static_cast<ptrdiff_t>(index), entries_.end());
    return true;
}

}  // namespace engine
