#include "common.hpp"

namespace engine {

void JournalLog::record(const std::string &action, const Registry &registry) {
    JournalEntry entry;
    entry.sequence = static_cast<int>(entries.size()) + 1;
    entry.action = action;
    entry.state = registry.snapshot();
    entries.push_back(entry);
}

std::size_t JournalLog::depth() const {
    return entries.size();
}

Status JournalLog::undo(int steps, Registry &registry, int &revision) {
    const int total = static_cast<int>(entries.size());
    if (steps <= 0 || steps > total) {
        revision = total;
        return Status::Empty;
    }
    const int target = total - steps;
    const JournalEntry saved = entries[static_cast<std::size_t>(target)];
    registry.restore(saved.state);
    entries.resize(static_cast<std::size_t>(target));
    revision = target;
    return Status::Ok;
}

std::string JournalLog::lastAction() const {
    if (entries.empty()) {
        return "";
    }
    return entries.back().action;
}

}  // namespace engine
