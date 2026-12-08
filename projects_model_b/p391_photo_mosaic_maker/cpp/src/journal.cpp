#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const string& mid, int cell, const string& prev,
                        const string& next) {
    JournalEntry entry;
    entry.cell = cell;
    entry.prev = prev;
    entry.next = next;
    entries_[mid].push_back(entry);
}

size_t JournalLog::depth(const string& mid) const {
    auto it = entries_.find(mid);
    return it == entries_.end() ? 0U : it->second.size();
}

bool JournalLog::erase(const string& mid) {
    return entries_.erase(mid) > 0;
}

int JournalLog::rollback(Registry& registry, const string& mid, i64 limit) {
    auto it = entries_.find(mid);
    if (it == entries_.end() || it->second.empty()) {
        return 0;
    }
    Mosaic* mosaic = registry.mosaic(mid);
    if (mosaic == nullptr) {
        return 0;
    }
    deque<JournalEntry>& stack = it->second;
    int reverted = 0;
    while (!stack.empty() && static_cast<i64>(reverted) < limit) {
        JournalEntry entry = stack.back();
        stack.pop_back();
        if (!entry.next.empty()) {
            registry.tile(entry.next)->stock += 1;
        }
        if (!entry.prev.empty()) {
            registry.tile(entry.prev)->stock -= 1;
        }
        mosaic->cells[static_cast<size_t>(entry.cell)] = entry.prev;
        reverted += 1;
    }
    return reverted;
}

vector<JournalEntry> JournalLog::history(const string& mid) const {
    auto it = entries_.find(mid);
    if (it == entries_.end()) {
        return {};
    }
    return vector<JournalEntry>(it->second.begin(), it->second.end());
}

}  // namespace engine
