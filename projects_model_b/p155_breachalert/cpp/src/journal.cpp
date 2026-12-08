#include "common.hpp"

namespace engine {

void JournalLog::record(const Registry &registry) {
    entries_.push_back(registry.snapshot());
}

std::size_t JournalLog::size() const {
    return entries_.size();
}

bool JournalLog::rollback(Registry &registry, i64 steps) {
    if (steps < 0 || static_cast<std::size_t>(steps) > entries_.size()) {
        return false;
    }
    if (steps > 0) {
        const std::size_t amount = static_cast<std::size_t>(steps);
        registry.restore(entries_[entries_.size() - amount]);
        entries_.erase(entries_.end() - amount, entries_.end());
    }
    return true;
}

void JournalLog::clear() {
    entries_.clear();
}

}  // namespace engine
