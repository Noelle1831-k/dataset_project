#include "common.hpp"

using namespace std;

namespace engine {

Journal::Journal() : frames_() {}

size_t Journal::depth() const { return frames_.size(); }

void Journal::push(const Snapshot &snapshot) {
    frames_.push_back(snapshot);
    while (static_cast<int>(frames_.size()) > JOURNAL_LIMIT) {
        frames_.pop_front();
    }
}

Snapshot Journal::pop(i64 count, int &restored) {
    Snapshot snapshot;
    restored = 0;
    while (static_cast<i64>(restored) < count && !frames_.empty()) {
        snapshot = frames_.back();
        frames_.pop_back();
        restored += 1;
    }
    return snapshot;
}

void Journal::clear() { frames_.clear(); }

}  // namespace engine
