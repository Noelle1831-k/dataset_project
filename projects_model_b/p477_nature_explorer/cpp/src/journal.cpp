#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Journal::Journal(i64 capacity) : capacity_(capacity) {}

void Journal::push(const JournalEntry &entry) {
    if (depth() >= capacity_) {
        entries_.pop_front();
    }
    entries_.push_back(entry);
}

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

bool Journal::popLast(JournalEntry &out) {
    if (entries_.empty()) {
        return false;
    }
    out = entries_.back();
    entries_.pop_back();
    return true;
}

bool Journal::empty() const {
    return entries_.empty();
}

}  // namespace engine
