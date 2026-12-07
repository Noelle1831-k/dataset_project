#include "common.hpp"

using namespace std;
using namespace engine;

size_t JournalLog::size() const {
    return records_.size();
}

bool JournalLog::isFull() const {
    return records_.size() >= kCapacity;
}

i64 JournalLog::clock() const {
    return now;
}

i64 JournalLog::push(const string& kind, const string& tid,
                     const Task& snapshot) {
    i64 previous = now;
    now += 1;
    UndoRecord record;
    record.kind = kind;
    record.tid = tid;
    record.snapshot = snapshot;
    record.previous = previous;
    records_.push_back(record);
    return now;
}

i64 JournalLog::rollback(Registry& registry, i64 steps) {
    i64 applied = 0;
    while (applied < steps && !records_.empty()) {
        UndoRecord record = records_.back();
        records_.pop_back();
        if (record.kind == "ADD") {
            registry.remove(record.tid);
        } else {
            registry.restore(record.tid, record.snapshot);
        }
        now = record.previous;
        applied += 1;
    }
    return applied;
}
