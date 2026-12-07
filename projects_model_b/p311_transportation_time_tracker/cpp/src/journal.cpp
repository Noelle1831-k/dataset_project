#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t capacity) : capacity_(capacity) {
    if (capacity_ == 0) {
        capacity_ = 1;
    }
}

void Journal::recordAbsent(const string &tid) {
    UndoRecord record;
    record.tid = tid;
    record.existed = false;
    if (records_.size() >= capacity_) {
        records_.pop_front();
    }
    records_.push_back(record);
}

void Journal::recordBefore(const Trip &trip) {
    UndoRecord record;
    record.tid = trip.tid;
    record.existed = true;
    record.trip = trip;
    if (records_.size() >= capacity_) {
        records_.pop_front();
    }
    records_.push_back(record);
}

size_t Journal::depth() const {
    return records_.size();
}

i64 Journal::rollback(Registry &registry, i64 steps) {
    i64 restored = 0;
    while (!records_.empty() && restored < steps) {
        UndoRecord record = records_.back();
        records_.pop_back();
        if (record.existed) {
            registry.put(record.trip);
        } else {
            registry.erase(record.tid);
        }
        ++restored;
    }
    return restored;
}
