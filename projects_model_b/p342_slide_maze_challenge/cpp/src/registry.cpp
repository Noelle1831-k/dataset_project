#include "common.hpp"
using namespace std;
using namespace engine;

RunState& Registry::start(const Level& level) {
  levels[level.id] = level;
  if (hasCurrent) {
    abandoned += 1;
  }
  starts += 1;
  current = newRun(level, nextRun);
  nextRun += 1;
  hasCurrent = true;
  return current;
}

RunState* Registry::currentPtr() {
  return hasCurrent ? &current : nullptr;
}

void Registry::finalize(RunState& run, i64 score) {
  if (run.finalized) {
    return;
  }
  run.finalized = true;
  if (run.status == "CLEARED") {
    Record row;
    row.run = run.runId;
    row.id = run.level.id;
    row.score = score;
    row.ticks = run.ticks;
    row.moves = run.moves;
    row.stars = static_cast<i64>(run.collected.size());
    records.push_back(row);
    clears += 1;
  } else if (run.status == "TRAPPED") {
    traps += 1;
  }
}

void Registry::revoke(int runId) {
  const size_t before = records.size();
  records.erase(std::remove_if(records.begin(), records.end(),
                               [runId](const Record& row) { return row.run == runId; }),
                records.end());
  if (records.size() < before) {
    clears = std::max<i64>(0, clears - 1);
  }
}
