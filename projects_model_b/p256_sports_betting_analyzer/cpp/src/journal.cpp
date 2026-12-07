#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

void Journal::capture(const vector<Match> &snapshot) {
  if (snapshots.size() == 32) snapshots.pop_front();
  snapshots.push_back(snapshot);
}

RewindResult Journal::rewind(i64 steps) {
  if (snapshots.empty()) throw ProtocolError("EMPTY");
  const i64 actual = min<i64>(steps, static_cast<i64>(snapshots.size()));
  RewindResult result;
  result.actual = actual;
  for (i64 count = 0; count < actual; ++count) {
    result.state = snapshots.back();
    snapshots.pop_back();
  }
  return result;
}

size_t Journal::depth() const { return snapshots.size(); }

}  // namespace engine
