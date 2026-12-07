#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal() {
    reset();
}

void Journal::reset() {
    events_.clear();
    history_.clear();
    sequence_ = 0;
}

void Journal::record(int turn, const string& action, const string& detail) {
    ++sequence_;
    Event event;
    event.seq = sequence_;
    event.turn = turn;
    event.action = action;
    event.detail = detail;
    events_.push_back(event);
}

void Journal::push(const Snapshot& snap) {
    history_.push_back(snap);
}

bool Journal::rewind(int steps, Snapshot& out) {
    if (steps < 1 || static_cast<size_t>(steps) > history_.size()) {
        return false;
    }
    const size_t index = history_.size() - static_cast<size_t>(steps);
    out = history_[index];
    history_.erase(history_.begin() + static_cast<long>(index), history_.end());
    return true;
}

vector<Event> Journal::recent(int limit) const {
    if (limit <= 0 || events_.empty()) {
        return {};
    }
    const size_t count = static_cast<size_t>(limit);
    const size_t start = events_.size() > count ? events_.size() - count : 0;
    return vector<Event>(events_.begin() + static_cast<long>(start), events_.end());
}

size_t Journal::event_count() const {
    return events_.size();
}
