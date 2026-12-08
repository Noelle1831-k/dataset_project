#include "common.hpp"
using namespace std;
using namespace engine;

ScoreParts engine::scoreParts(const RunState& run) {
  ScoreParts parts;
  parts.base = 100 * static_cast<i64>(run.collected.size());
  parts.efficiency = std::max<i64>(0, 300 - 4 * run.ticks);
  parts.completion = run.status == "CLEARED" ? 200 : 0;
  parts.penalty = run.status == "TRAPPED" ? 150 : 0;
  parts.score = std::max<i64>(0, parts.base + parts.efficiency +
                                    parts.completion - parts.penalty);
  return parts;
}

i64 engine::medianInt(const vector<i64>& values) {
  if (values.empty()) {
    return 0;
  }
  vector<i64> ordered = values;
  std::sort(ordered.begin(), ordered.end());
  const size_t mid = ordered.size() / 2;
  if (ordered.size() % 2 == 1) {
    return ordered[mid];
  }
  return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 engine::percentileInt(const vector<i64>& values, int percent) {
  if (values.empty()) {
    return 0;
  }
  vector<i64> ordered = values;
  std::sort(ordered.begin(), ordered.end());
  const size_t index = ((ordered.size() - 1) * static_cast<size_t>(percent)) / 100;
  return ordered[index];
}

string engine::formatRow(int rank, const Record& row) {
  return std::to_string(rank) + " id=" + row.id + " score=" + std::to_string(row.score) +
         " ticks=" + std::to_string(row.ticks) + " moves=" + std::to_string(row.moves) +
         " stars=" + std::to_string(row.stars);
}
