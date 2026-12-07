#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t capacity) : capacity_(capacity) {}

size_t Journal::depth() const {
    return frames_.size();
}

bool Journal::empty() const {
    return frames_.empty();
}

void Journal::record(const Snapshot &payload) {
    if (frames_.size() >= capacity_) {
        frames_.pop_front();
    }
    frames_.push_back(payload);
}

i64 Journal::undo(Repository &repository, i64 limit) {
    i64 applied = 0;
    while (applied < limit && !frames_.empty()) {
        Snapshot payload = frames_.back();
        frames_.pop_back();
        repository.restore(payload);
        applied += 1;
    }
    return applied;
}

string Journal::summary() const {
    return "frames=" + to_string(frames_.size()) +
           " capacity=" + to_string(capacity_);
}
