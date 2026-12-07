#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

string format_state(const Kingdom& realm) {
  string line = "turn=" + to_string(realm.turn) + " gold=" + to_string(realm.gold) +
                " food=" + to_string(realm.food) + " wood=" + to_string(realm.wood) +
                " stone=" + to_string(realm.stone) + " pop=" + to_string(realm.pop) +
                " army=" + to_string(realm.army) + " defense=" + to_string(realm.defense()) +
                " structures=" + to_string(realm.structures.size()) +
                " score=" + to_string(realm.score());
  return line;
}

Summary summarize(const vector<Structure>& items) {
  Summary summary;
  if (items.empty()) {
    return summary;
  }
  vector<i64> scores;
  i64 level_total = 0;
  for (size_t index = 0; index < items.size(); ++index) {
    scores.push_back(SCORE_PER_LEVEL[items[index].kind] * items[index].level);
    level_total += items[index].level;
  }
  sort(scores.begin(), scores.end());
  i64 count = static_cast<i64>(scores.size());
  i64 middle = count / 2;
  i64 median = 0;
  if (count % 2 == 1) {
    median = scores[static_cast<size_t>(middle)];
  } else {
    median = (scores[static_cast<size_t>(middle - 1)] + scores[static_cast<size_t>(middle)]) / 2;
  }
  i64 total = 0;
  for (size_t index = 0; index < scores.size(); ++index) {
    total += scores[index];
  }
  summary.matched = count;
  summary.total_score = total;
  summary.mean_level_x10 = level_total * 10 / count;
  summary.median_score = median;
  summary.max_score = scores.back();
  return summary;
}

string format_header(const Summary& summary, size_t shown) {
  string line = "REPORT ok=1 matched=" + to_string(summary.matched) +
                " shown=" + to_string(shown) + " total_score=" + to_string(summary.total_score) +
                " mean_level_x10=" + to_string(summary.mean_level_x10) +
                " median_score=" + to_string(summary.median_score) +
                " max_score=" + to_string(summary.max_score);
  return line;
}

string format_row(const Structure& item) {
  string line = "ROW id=" + to_string(item.sid) + " type=" + kind_name(item.kind) +
                " level=" + to_string(item.level) +
                " score=" + to_string(SCORE_PER_LEVEL[item.kind] * item.level);
  return line;
}

}  // namespace engine
