#include "common.hpp"

namespace engine {

void Journal::push(const Registry &reg) {
    entries_.push_back(reg.snapshot());
    if (entries_.size() > static_cast<std::size_t>(HISTORY_CAP)) {
        entries_.erase(entries_.begin());
    }
}

std::size_t Journal::depth() const {
    return entries_.size();
}

std::size_t Journal::restore(Registry &reg, std::size_t steps) {
    if (entries_.empty()) {
        fail("EMPTY");
    }
    std::size_t undone = steps;
    if (undone > entries_.size()) {
        undone = entries_.size();
    }
    const std::vector<Route> &target = entries_[entries_.size() - undone];
    reg.load(target);
    entries_.resize(entries_.size() - undone);
    return undone;
}

}  // namespace engine
