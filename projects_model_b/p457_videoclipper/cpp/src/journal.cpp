#include "common.hpp"

#include <utility>

namespace engine {

JournalLog::JournalLog() {
    history_.push_back(ClipMap{});
}

std::size_t JournalLog::revision() const {
    return history_.size() - 1;
}

bool JournalLog::can_restore(std::size_t target) const {
    return target <= revision();
}

std::size_t JournalLog::commit(ClipMap snapshot) {
    history_.push_back(std::move(snapshot));
    return revision();
}

bool JournalLog::rollback(i64 target, ClipMap &selected) {
    if (target < 0) {
        return false;
    }
    const std::size_t revision_target = static_cast<std::size_t>(target);
    if (!can_restore(revision_target)) {
        return false;
    }
    selected = history_[revision_target];
    history_.resize(revision_target + 1);
    return true;
}

std::size_t JournalLog::depth() const {
    return history_.size();
}

}  // namespace engine
