#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::clear() {
    frames_.clear();
}

void JournalLog::record(const Frame &frame) {
    frames_.push_back(frame);
}

i64 JournalLog::depth() const {
    return static_cast<i64>(frames_.size());
}

optional<Frame> JournalLog::take(i64 steps) {
    if (steps < 1 || steps > static_cast<i64>(frames_.size())) return nullopt;
    Frame restored;
    for (i64 count = 0; count < steps; ++count) {
        restored = frames_.back();
        frames_.pop_back();
    }
    return restored;
}
