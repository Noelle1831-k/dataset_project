#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::reset() {
  entries.clear();
}

void Journal::record(const string& label, const RunState& run) {
  static_cast<void>(label);
  entries.push_back(capture(run));
  while (entries.size() > capacity) {
    entries.pop_front();
  }
}

size_t Journal::size() const {
  return entries.size();
}

int Journal::undo(RunState& run, int requested) {
  const int actual = std::min<int>(requested, static_cast<int>(entries.size()));
  Snapshot target;
  bool hasTarget = false;
  for (int step = 0; step < actual; ++step) {
    target = entries.back();
    entries.pop_back();
    hasTarget = true;
  }
  if (hasTarget) {
    restore(run, target);
  }
  return actual;
}
