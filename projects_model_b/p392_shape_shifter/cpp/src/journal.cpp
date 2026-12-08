#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::reset() {
  frames_.clear();
}

size_t JournalLog::count() const {
  return frames_.size();
}

void JournalLog::capture(const Snapshot &snapshot) {
  if (frames_.size() >= static_cast<size_t>(MAX_HISTORY)) frames_.erase(frames_.begin());
  frames_.push_back(snapshot);
}

Snapshot JournalLog::undo(int steps) {
  if (steps < 1 || static_cast<size_t>(steps) > frames_.size()) {
    throw ProtocolError("HISTORY");
  }
  Snapshot target;
  for (int i = 0; i < steps; ++i) {
    target = frames_.back();
    frames_.pop_back();
  }
  return target;
}
