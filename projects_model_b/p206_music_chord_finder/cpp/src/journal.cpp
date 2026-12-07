#include "common.hpp"

namespace engine {
namespace {

constexpr std::size_t MAX_HISTORY = 64;

}  // namespace

void JournalLog::record(const Snapshot &snapshot) {
    if (history_.size() >= MAX_HISTORY) {
        history_.pop_front();
    }
    history_.push_back(snapshot);
}

std::size_t JournalLog::available() const {
    return history_.size();
}

Result JournalLog::rollback(Registry &registry, i64 steps) {
    if (steps < 1 || static_cast<std::size_t>(steps) > history_.size()) {
        return fail(Status::NoHistory);
    }
    const Snapshot target = history_[history_.size() - static_cast<std::size_t>(steps)];
    history_.erase(history_.end() - steps, history_.end());
    registry.restore(target);
    return Result{Status::Ok, std::vector<std::string>{
        "OK ROLLBACK steps=" + std::to_string(steps)
        + " count=" + std::to_string(registry.count())}};
}

}  // namespace engine
