#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::reset(const Frame& frame) {
    frames_.clear();
    frames_.push_back(frame);
}

void JournalLog::capture(const Frame& frame) {
    frames_.push_back(frame);
}

size_t JournalLog::depth() const {
    return frames_.size();
}

bool JournalLog::rollback(int steps, Frame& restored) {
    if (steps < 1 || steps >= static_cast<int>(frames_.size())) {
        return false;
    }
    frames_.erase(frames_.end() - steps, frames_.end());
    restored = frames_.back();
    return true;
}
