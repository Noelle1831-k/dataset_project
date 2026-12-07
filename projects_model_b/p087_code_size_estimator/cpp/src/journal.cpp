#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(const string &id, const Snapshot &before) {
    if (entries_.size() >= limit_) {
        entries_.pop_front();
    }
    entries_.push_back(Entry{id, before});
}

size_t JournalLog::depth() const {
    return entries_.size();
}

size_t JournalLog::rollback(Registry &registry, size_t steps) {
    size_t applied = 0;
    while (applied < steps && !entries_.empty()) {
        const Entry entry = entries_.back();
        entries_.pop_back();
        registry.restore(entry.id, entry.before);
        ++applied;
    }
    return applied;
}

void JournalLog::clear() {
    entries_.clear();
}
