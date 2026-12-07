#include "common.hpp"

using namespace std;

namespace engine {

namespace {
constexpr size_t kMaxDepth = 1200;
}

void JournalLog::reset(const Snapshot& state) {
  states_.clear();
  states_.push_back(state);
}

void JournalLog::record(const Snapshot& state) {
  states_.push_back(state);
  while (states_.size() > kMaxDepth) states_.erase(states_.begin());
}

i64 JournalLog::depth() const {
  return static_cast<i64>(states_.size()) - 1;
}

Snapshot JournalLog::rollback(i64 steps) {
  if (steps < 1 || steps > depth()) throw CliError(Status::Empty);
  size_t count = static_cast<size_t>(steps);
  size_t index = states_.size() - count - 1;
  Snapshot target = states_[index];
  states_.erase(states_.begin() + static_cast<ptrdiff_t>(index + 1), states_.end());
  return target;
}

}  // namespace engine
