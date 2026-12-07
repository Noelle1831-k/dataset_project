#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::push(const string &kind, i64 id, const Record *oldRecord) {
    Entry entry;
    entry.kind = kind;
    entry.id = id;
    entry.hadOld = oldRecord != nullptr;
    if (oldRecord != nullptr) entry.oldRecord = *oldRecord;
    entries_.push_back(entry);
}

i64 JournalLog::rollback(Registry &registry, i64 steps) {
    i64 actual = 0;
    while (actual < steps && !entries_.empty()) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.hadOld) {
            registry.put(entry.oldRecord);
        } else {
            registry.discard(entry.id);
        }
        ++actual;
    }
    return actual;
}

size_t JournalLog::depth() const {
    return entries_.size();
}
