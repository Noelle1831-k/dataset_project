#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(const string &ident, const Filter *previous) {
  // Store a defensive pre-image before the live record changes.
  Entry entry;
  entry.ident = ident;
  entry.had = previous != nullptr;
  if (previous != nullptr) {
    entry.previous = dom_clone(*previous);
  }
  entries_.push_back(entry);
}

i64 Journal::depth() const {
  // Number of replayable snapshots remaining.
  return static_cast<i64>(entries_.size());
}

i64 Journal::replay(Registry &registry, i64 steps) {
  // Undo up to `steps` snapshots, newest first.
  i64 applied = 0;
  while (applied < steps && !entries_.empty()) {
    const Entry entry = entries_.back();
    entries_.pop_back();
    if (entry.had) {
      Filter copy = dom_clone(entry.previous);
      registry.restore(entry.ident, &copy);
    } else {
      registry.restore(entry.ident, nullptr);
    }
    applied += 1;
  }
  return applied;
}

}  // namespace engine
