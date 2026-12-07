#include "common.hpp"

namespace engine {

JournalLog::JournalLog(std::size_t capacity) : capacity_(capacity) {}

void JournalLog::record(const std::vector<Envelope> &envelopes, i64 alerts) {
  while (frames_.size() >= capacity_) {
    frames_.pop_front();
  }
  frames_.push_back(snapshotOf(envelopes, alerts));
}

std::size_t JournalLog::depth() const {
  return frames_.size();
}

void JournalLog::reset() {
  frames_.clear();
}

bool JournalLog::rollback(i64 steps, std::vector<Envelope> &out, i64 &alertsOut) {
  if (steps < 1 || static_cast<std::size_t>(steps) > frames_.size()) {
    return false;
  }
  std::size_t target = frames_.size() - static_cast<std::size_t>(steps);
  Snapshot snap = frames_[target];
  frames_.resize(target);
  out = restoreSnapshot(snap, alertsOut);
  return true;
}

}  // namespace engine
