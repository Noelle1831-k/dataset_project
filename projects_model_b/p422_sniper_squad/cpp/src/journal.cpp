#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::reset(const Registry &state) {
    frames_.clear();
    frames_.push_back(state);
}

void JournalLog::commit(const Registry &state) {
    frames_.push_back(state);
}

size_t JournalLog::depth() const {
    return frames_.empty() ? 0 : frames_.size() - 1;
}

JournalLog::Rewind JournalLog::rollback(size_t steps) {
    size_t history = depth();
    if (steps < 1 || steps > history) fail("rollback");
    size_t target = frames_.size() - 1 - steps;
    Rewind rewind;
    rewind.state = frames_[target];
    rewind.history = history;
    frames_.resize(target + 1);
    return rewind;
}
