#include "common.hpp"
using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t capacity) : capacity_(capacity) {}

void JournalLog::capture(const Snapshot &state) {
    states_.push_back(state);
    if (states_.size() > capacity_) {
        states_.pop_front();
    }
}

pair<i64, i64> JournalLog::undo(Registry &registry, i64 steps) {
    if (states_.empty()) {
        throw ProtocolError("EMPTY", "nothing to roll back");
    }
    i64 take = min<i64>(steps, static_cast<i64>(states_.size()));
    Snapshot target = states_[states_.size() - static_cast<size_t>(take)];
    registry.restore(target);
    states_.erase(states_.end() - static_cast<size_t>(take), states_.end());
    return {take, static_cast<i64>(states_.size())};
}

size_t JournalLog::depth() const {
    return states_.size();
}
