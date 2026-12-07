#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

size_t Journal::depth() const {
  return records.size();
}

void Journal::push(const map<string, DanceClass>& snap) {
  records.push_back(snap);
  while (static_cast<int>(records.size()) > JOURNAL_DEPTH) {
    records.pop_front();
  }
}

bool Journal::rewind(i64 steps, map<string, DanceClass>& out) {
  if (steps < 1 || steps > static_cast<i64>(records.size())) {
    return false;
  }
  i64 keep = static_cast<i64>(records.size()) - steps;
  if (keep > 0) {
    out = records[static_cast<size_t>(keep - 1)];
  } else {
    out = map<string, DanceClass>();
  }
  while (static_cast<i64>(records.size()) > keep) {
    records.pop_back();
  }
  return true;
}
}  // namespace engine
