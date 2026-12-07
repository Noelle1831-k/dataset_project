#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string& action, const string& story_id,
                     const Story& before, bool has_before, const Story& after) {
    if (entries_.size() >= MAX_HISTORY) entries_.pop_front();
    JournalEntry entry;
    entry.action = action;
    entry.story_id = story_id;
    entry.has_before = has_before;
    entry.before = before;
    entry.after = after;
    entries_.push_back(entry);
}

bool Journal::undo(Registry& registry, i64 count) {
    if (count < 1 || count > static_cast<i64>(entries_.size())) return false;
    for (i64 i = 0; i < count; ++i) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.has_before) {
            registry.restore(entry.before);
        } else {
            Story removed;
            registry.remove(entry.story_id, removed);
        }
    }
    return true;
}

size_t Journal::size() const {
    return entries_.size();
}
