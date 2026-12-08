#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &action, const Entity &entity,
                        const Entity *before) {
    JournalEntry entry;
    entry.action = action;
    entry.ident = entity.ident;
    entry.has_before = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entries_.push_back(entry);
}

i64 JournalLog::rollback(Registry &registry, i64 amount) {
    i64 applied = 0;
    while (applied < amount && !entries_.empty()) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.action == "create") {
            registry.drop(entry.ident);
        } else {
            registry.restore(entry.before);
        }
        ++applied;
    }
    return applied;
}

size_t JournalLog::remaining() const {
    return entries_.size();
}

string JournalLog::last_action() const {
    if (entries_.empty()) {
        return "EMPTY";
    }
    return entries_.back().action;
}
