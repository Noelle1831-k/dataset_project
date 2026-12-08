#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine::met {
i64 median(const vector<i64> &values) {
  if (values.empty()) return 0;
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  size_t middle = ordered.size() / 2;
  if (ordered.size() % 2 == 1) return ordered[middle];
  return (ordered[middle - 1] + ordered[middle]) / 2;
}

vector<string> report(const unordered_map<string, Strategy> &items) {
  if (items.empty()) {
    return {"REPORT strategies=0 moves=0 total_score=0 avg_score=0 median_score=0 max_score=0 min_score=0"};
  }
  i64 count = static_cast<i64>(items.size());
  i64 total = reg::totalScore(items);
  i64 moves = reg::totalMoves(items);
  vector<i64> scores;
  for (const auto &entry : items) scores.push_back(entry.second.score);
  i64 high = *max_element(scores.begin(), scores.end());
  i64 low = *min_element(scores.begin(), scores.end());
  vector<string> lines{"REPORT strategies=" + to_string(count) + " moves=" + to_string(moves) +
    " total_score=" + to_string(total) + " avg_score=" + to_string(total / count) +
    " median_score=" + to_string(median(scores)) + " max_score=" + to_string(high) +
    " min_score=" + to_string(low)};
  for (Archetype archetype : {Archetype::Rush, Archetype::Control, Archetype::Econ, Archetype::Hybrid}) {
    i64 groupCount = 0, groupMoves = 0, groupScore = 0;
    for (const auto &entry : items) {
      if (entry.second.archetype != archetype) continue;
      groupCount += 1;
      groupMoves += entry.second.moves;
      groupScore += entry.second.score;
    }
    if (groupCount == 0) continue;
    lines.push_back("ARCH " + dom::archName(archetype) + " count=" + to_string(groupCount) +
      " moves=" + to_string(groupMoves) + " score=" + to_string(groupScore) +
      " avg=" + to_string(groupScore / groupCount));
  }
  return lines;
}
}
