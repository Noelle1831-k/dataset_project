#include "common.hpp"

using namespace std;

namespace engine {

JournalEntry Journal::record(const Roll &roll) {
    seq += 1;
    JournalEntry entry;
    entry.seq = seq;
    entry.rollId = roll.id;
    entry.sum = roll.sum;
    entries.push_back(entry);
    return entry;
}

i64 Journal::depth() const {
    return static_cast<i64>(entries.size());
}

vector<i64> Journal::snapshot() const {
    vector<i64> ids;
    for (size_t i = 0; i < entries.size(); ++i) {
        ids.push_back(entries[i].rollId);
    }
    return ids;
}

vector<JournalEntry> Journal::rollback(i64 amount, Registry &registry) {
    vector<JournalEntry> removed;
    for (i64 i = 0; i < amount; ++i) {
        JournalEntry entry = entries.back();
        entries.pop_back();
        registry.remove(entry.rollId);
        removed.push_back(entry);
    }
    return removed;
}

i64 Journal::lastId() const {
    if (entries.empty()) {
        return 0;
    }
    return entries.back().rollId;
}

bool Journal::contains(i64 rollId) const {
    for (size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].rollId == rollId) {
            return true;
        }
    }
    return false;
}

}
