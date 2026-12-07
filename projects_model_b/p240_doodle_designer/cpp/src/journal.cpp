#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &action, const string &layer_id, const Layer *before) {
    JournalEntry entry;
    entry.action = action;
    entry.layer_id = layer_id;
    entry.has_before = before != nullptr;
    if (before != nullptr) entry.before = clone_layer(*before);
    entries_.push_back(entry);
}

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

i64 Journal::rollback(Registry &registry, i64 steps) {
    if (entries_.empty()) return -1;
    const i64 actual = min<i64>(steps, static_cast<i64>(entries_.size()));
    i64 replayed = 0;
    while (replayed < actual) {
        const JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.action == "CREATE" || !entry.has_before) {
            registry.remove(entry.layer_id);
        } else {
            registry.restore(entry.before);
        }
        replayed += 1;
    }
    return replayed;
}
