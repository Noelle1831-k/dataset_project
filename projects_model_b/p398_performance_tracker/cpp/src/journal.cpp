#include "common.hpp"

namespace engine {

void JournalLog::record(const Player &before, const Player &after) {
    histories_[after.name].push_back(JournalEntry{before, after});
}

std::size_t JournalLog::depth(const std::string &name) const {
    auto item = histories_.find(name);
    return item == histories_.end() ? 0 : item->second.size();
}

void JournalLog::clear(const std::string &name) {
    histories_.erase(name);
}

std::size_t JournalLog::rollback(Player &player, std::size_t steps) {
    auto item = histories_.find(player.name);
    if (item == histories_.end()) {
        return 0;
    }
    auto &history = item->second;
    std::size_t actual = std::min(steps, history.size());
    if (actual == 0) {
        return 0;
    }
    const JournalEntry &base = history[history.size() - actual];
    dom_restore(player, base.before.metrics);
    for (std::size_t i = 0; i < actual; ++i) {
        history.pop_back();
    }
    replay_total += static_cast<i64>(actual);
    return actual;
}

} // namespace engine
