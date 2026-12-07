#include "common.hpp"

namespace engine {

void Journal::record(const Snapshot &snapshot) {
    history_.push_back(snapshot);
}

std::size_t Journal::size() const {
    return history_.size();
}

i64 Journal::rollbacks() const {
    return rollbackCount_;
}

std::size_t Journal::rollback(Registry &reg, std::size_t steps) {
    if (history_.empty() || steps == 0) {
        return 0;
    }
    const std::size_t actual = std::min(steps, history_.size());
    for (std::size_t index = 0; index < actual; ++index) {
        reg.restore(history_.back());
        history_.pop_back();
    }
    ++rollbackCount_;
    return actual;
}

}  // namespace engine
