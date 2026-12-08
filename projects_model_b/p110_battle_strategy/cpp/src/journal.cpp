#include "common.hpp"

namespace engine {

using namespace std;

JournalLog::JournalLog(size_t capacity) : capacity_(capacity) {}

void JournalLog::clear() {
    entries_.clear();
}

void JournalLog::record(const Snapshot &snapshot) {
    entries_.push_back(snapshot);
    while (entries_.size() > capacity_) {
        entries_.pop_front();
    }
}

bool JournalLog::pop(Snapshot &out) {
    if (entries_.empty()) {
        return false;
    }
    out = entries_.back();
    entries_.pop_back();
    return true;
}

size_t JournalLog::depth() const {
    return entries_.size();
}

bool JournalLog::empty() const {
    return entries_.empty();
}

size_t JournalLog::remaining() const {
    return capacity_ - entries_.size();
}

}  // namespace engine
