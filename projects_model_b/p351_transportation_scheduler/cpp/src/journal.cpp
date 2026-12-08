#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t capacity) : capacity_(capacity) {}

void JournalLog::record(const vector<Trip> &state) {
    if (history_.size() >= capacity_) {
        history_.pop_front();
    }
    history_.push_back(state);
}

size_t JournalLog::depth() const {
    return history_.size();
}

vector<Trip> JournalLog::rollback(i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > history_.size()) {
        fail("ERR BAD_ROLLBACK");
    }
    vector<Trip> target;
    for (i64 count = 0; count < steps; ++count) {
        target = history_.back();
        history_.pop_back();
    }
    return target;
}

void JournalLog::clear() {
    history_.clear();
}
