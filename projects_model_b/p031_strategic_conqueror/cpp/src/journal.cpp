#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear() { frames_.clear(); }

bool Journal::empty() const { return frames_.empty(); }

bool Journal::full() const { return static_cast<int>(frames_.size()) >= MAX_FRAMES; }

int Journal::size() const { return static_cast<int>(frames_.size()); }

void Journal::record(const Frame &frame) {
  if (full()) frames_.pop_front();
  frames_.push_back(frame);
}

Status Journal::rewind(int steps, Frame &frame) {
  if (steps <= 0 || steps > static_cast<int>(frames_.size())) {
    return empty() ? Status::Empty : Status::Range;
  }
  size_t offset = frames_.size() - static_cast<size_t>(steps);
  frame = frames_[offset];
  frames_.erase(frames_.begin() + static_cast<long>(offset), frames_.end());
  return Status::Ok;
}
