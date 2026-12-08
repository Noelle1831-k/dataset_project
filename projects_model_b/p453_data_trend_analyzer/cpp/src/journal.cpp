#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &kind, const string &ident,
                        i64 period, i64 value, const string &label) {
    JournalEntry entry;
    entry.kind = kind;
    entry.ident = ident;
    entry.period = period;
    entry.value = value;
    entry.label = label;
    entries_.push_back(entry);
}

i64 JournalLog::trim(i64 steps) {
    i64 actual = steps;
    if (actual > static_cast<i64>(entries_.size())) {
        actual = static_cast<i64>(entries_.size());
    }
    if (actual > 0) {
        entries_.erase(entries_.end() - static_cast<long>(actual), entries_.end());
    }
    return actual;
}

size_t JournalLog::depth() const { return entries_.size(); }

const vector<JournalEntry> &JournalLog::entries() const { return entries_; }

void JournalLog::replay(Registry &registry) {
    for (const JournalEntry &entry : entries_) {
        applyEntry(registry, entry);
    }
}

void engine::applyEntry(Registry &registry, const JournalEntry &entry) {
    if (entry.kind == "REGISTER") {
        registry.create(makeSeries(entry.ident, entry.label));
        return;
    }
    Series *series = registry.get(entry.ident);
    if (series == nullptr) { return; }
    if (entry.kind == "APPEND") {
        appendPoint(*series, entry.period, entry.value);
    } else if (entry.kind == "REMOVE_POINT") {
        removePoint(*series, entry.period);
    } else if (entry.kind == "REMOVE_SERIES") {
        registry.remove(entry.ident);
    }
}
