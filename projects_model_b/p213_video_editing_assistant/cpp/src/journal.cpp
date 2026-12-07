#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(i64 limit) : limit_(limit) {}

void JournalLog::record(const vector<Clip> &snapshot) {
    if (static_cast<i64>(history_.size()) >= limit_) {
        history_.pop_front();
    }
    history_.push_back(snapshot);
}

size_t JournalLog::depth() const {
    return history_.size();
}

vector<Clip> JournalLog::undo(i64 steps) {
    if (history_.empty()) {
        throw ProtocolError{"EMPTY"};
    }
    if (steps < 1 || steps > static_cast<i64>(history_.size())) {
        throw ProtocolError{"RANGE"};
    }
    const size_t target = history_.size() - static_cast<size_t>(steps);
    const vector<Clip> snapshot = history_[target];
    history_.resize(target);
    return snapshot;
}

void JournalLog::clear() {
    history_.clear();
}
