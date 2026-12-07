#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const std::string &kind, const std::string &tid,
                     bool had_before, const Task &before) {
    JournalEntry entry;
    entry.kind = kind;
    entry.tid = tid;
    entry.had_before = had_before;
    entry.before = before;
    entries_.push_back(entry);
}

std::size_t Journal::size() const {
    return entries_.size();
}

i64 Journal::rollback(Registry &registry, i64 requested) {
    i64 applied = 0;
    while (applied < requested && !entries_.empty()) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.had_before) {
            registry.replace(entry.before);
        } else {
            registry.remove(entry.tid);
        }
        ++applied;
    }
    return applied;
}
