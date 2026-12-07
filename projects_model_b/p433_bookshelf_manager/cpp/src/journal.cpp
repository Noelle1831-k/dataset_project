#include "common.hpp"
using namespace std;
using namespace engine;

Journal::Journal(size_t capacity) : capacity_(capacity) {}

void Journal::record(const string &id, bool had, const Book &previous) {
    JournalEntry entry;
    entry.id = id;
    entry.had = had;
    entry.previous = previous;
    entries_.push_back(entry);
    if (entries_.size() > capacity_) {
        entries_.pop_front();
    }
}

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

void Journal::clear() {
    entries_.clear();
}

i64 Journal::rollback(i64 steps, Registry &registry) {
    i64 applied = 0;
    while (applied < steps && !entries_.empty()) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        registry.restore(entry.id, entry.had, entry.previous);
        ++applied;
    }
    return applied;
}

vector<JournalEntry> Journal::recent(size_t limit) const {
    vector<JournalEntry> result;
    if (limit == 0) return result;
    size_t start = entries_.size() > limit ? entries_.size() - limit : 0;
    for (size_t index = entries_.size(); index > start; --index) {
        result.push_back(entries_[index - 1]);
    }
    return result;
}
