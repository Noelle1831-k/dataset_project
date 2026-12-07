#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string &action, const string &learner_id,
                     const Learner *before) {
    JournalEntry entry;
    entry.action = action;
    entry.learner_id = learner_id;
    entry.present = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entries_.push_back(entry);
}

i64 Journal::replay(Registry &registry, i64 steps) {
    i64 restored = 0;
    while (restored < steps && !entries_.empty()) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (!entry.present) {
            registry.remove(entry.learner_id);
        } else {
            registry.replace(entry.before);
        }
        restored += 1;
    }
    return restored;
}
