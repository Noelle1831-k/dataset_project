#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal() {
  Snapshot origin;
  origin.seq = 0;
  origin.kind = "INIT";
  entries.push_back(origin);
}

int Journal::record(const string &kind, const Registry &registry) {
  sequence += 1;
  Snapshot snap;
  snap.seq = sequence;
  snap.kind = kind;
  snap.state = registry.export_state();
  entries.push_back(snap);
  return sequence;
}

int Journal::depth() const {
  return static_cast<int>(entries.size()) - 1;
}

int Journal::rollback(int steps, Registry &registry) {
  if (steps < 1 || steps > depth()) {
    return 0;
  }
  const size_t index = entries.size() - 1 - static_cast<size_t>(steps);
  registry.load_state(entries[index].state);
  entries.resize(index + 1);
  sequence = entries[index].seq;
  return static_cast<int>(registry.count());
}
