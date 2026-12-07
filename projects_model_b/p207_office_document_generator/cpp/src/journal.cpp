#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &snapshot) { entries.push_back(snapshot); }

size_t Journal::depth() const { return entries.size(); }

bool Journal::replay(size_t steps, ReplayResult &out) {
  if (entries.empty()) {
    return false;
  }
  ReplayResult state;
  size_t applied = 0;
  while (applied < steps && !entries.empty()) {
    state = decodeSnapshot(entries.back());
    entries.pop_back();
    applied += 1;
  }
  state.applied = applied;
  out = state;
  return true;
}
