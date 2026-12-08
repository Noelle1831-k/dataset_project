#include "common.hpp"

namespace engine {

JournalLog::JournalLog(std::size_t depth) : depth_(depth) {}

void JournalLog::record(const Panel& panel) {
    auto& stack = stacks_[panel.name];
    Snapshot snapshot;
    snapshot.next_slot = panel.next_slot;
    snapshot.placements = panel.placements;
    stack.push_back(std::move(snapshot));
    while (stack.size() > depth_) {
        stack.pop_front();
    }
}

std::size_t JournalLog::levels(const std::string& name) const {
    const auto found = stacks_.find(name);
    return found == stacks_.end() ? 0 : found->second.size();
}

std::size_t JournalLog::rollback(Panel& panel, i64 steps) {
    const std::size_t available = levels(panel.name);
    if (steps < 1 || static_cast<std::size_t>(steps) > available) {
        throw ProtocolError("NO_HISTORY");
    }
    auto found = stacks_.find(panel.name);
    Snapshot restored;
    for (i64 count = 0; count < steps; ++count) {
        restored = std::move(found->second.back());
        found->second.pop_back();
    }
    panel.next_slot = restored.next_slot;
    panel.placements = std::move(restored.placements);
    return static_cast<std::size_t>(steps);
}

}  // namespace engine
