#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog() : events_(0) {}

void JournalLog::reset(const StoreState& state, const string& label) {
    states_.clear();
    labels_.clear();
    states_.push_back(state);
    labels_.push_back(label);
    events_ = 1;
}

void JournalLog::record(const StoreState& state, const string& label) {
    states_.push_back(state);
    labels_.push_back(label);
    events_ += 1;
}

i64 JournalLog::depth() const {
    if (states_.empty()) {
        return 0;
    }
    return static_cast<i64>(states_.size()) - 1;
}

StoreState JournalLog::rollback(i64 steps) {
    if (states_.empty() || steps > depth()) {
        throw Fault(Status::History, "ERR HISTORY");
    }
    const size_t index = states_.size() - static_cast<size_t>(steps) - 1;
    StoreState restored = states_[index];
    states_.resize(index + 1);
    labels_.resize(index + 1);
    events_ = static_cast<i64>(states_.size());
    return restored;
}

i64 JournalLog::events() const {
    return events_;
}
