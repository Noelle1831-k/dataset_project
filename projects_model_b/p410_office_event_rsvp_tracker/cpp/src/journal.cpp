#include "common.hpp"

#include <algorithm>
#include <utility>
#include <vector>

namespace engine {

void JournalLog::record(const std::string& id, const std::optional<Event>& snapshot) {
    JournalEntry entry;
    entry.event_id = id;
    entry.had_event = snapshot.has_value();
    if (snapshot.has_value()) entry.snapshot = *snapshot;
    entries_.push_back(entry);
}

void JournalLog::discard(const std::string& id) {
    entries_.erase(std::remove_if(entries_.begin(), entries_.end(),
        [&id](const JournalEntry& entry) { return entry.event_id == id; }),
        entries_.end());
}

std::pair<Status, int> JournalLog::rollback(Registry& registry, const std::string& id,
                                            int steps) {
    std::vector<int> selected;
    for (int index = static_cast<int>(entries_.size()) - 1; index >= 0; --index) {
        if (entries_[static_cast<std::size_t>(index)].event_id == id) {
            selected.push_back(index);
            if (static_cast<int>(selected.size()) == steps) break;
        }
    }
    if (selected.empty()) return {Status::Empty, 0};
    const int oldest = selected.back();
    const JournalEntry& entry = entries_[static_cast<std::size_t>(oldest)];
    if (!entry.had_event) {
        registry.remove(id);
    } else {
        registry.put(entry.snapshot);
    }
    std::vector<bool> doomed(entries_.size(), false);
    for (int index : selected) doomed[static_cast<std::size_t>(index)] = true;
    std::vector<JournalEntry> kept;
    for (std::size_t index = 0; index < entries_.size(); ++index) {
        if (!doomed[index]) kept.push_back(entries_[index]);
    }
    entries_ = std::move(kept);
    return {Status::Ok, static_cast<int>(selected.size())};
}

}  // namespace engine
