#include "common.hpp"
using namespace std;
using namespace engine;

Summary engine::metCompute(const vector<Fighter> &fighters) {
  Summary stats;
  vector<i64> scores;
  for (const Fighter &fighter : fighters) {
    stats.totalScore += fighter.score;
    scores.push_back(fighter.score);
    if (fighter.status == kActive) stats.active += 1;
  }
  stats.ko = static_cast<i64>(fighters.size()) - stats.active;
  if (!fighters.empty()) stats.mean = stats.totalScore / static_cast<i64>(fighters.size());
  if (!scores.empty()) {
    sort(scores.begin(), scores.end());
    size_t middle = scores.size() / 2;
    if (scores.size() % 2 == 1) {
      stats.median = scores[middle];
    } else {
      stats.median = (scores[middle - 1] + scores[middle]) / 2;
    }
    stats.maxScore = scores.back();
  }
  return stats;
}

string engine::metSummaryLine(const vector<Fighter> &fighters) {
  Summary stats = metCompute(fighters);
  ostringstream out;
  out << "SUMMARY count=" << fighters.size() << " active=" << stats.active
      << " ko=" << stats.ko << " total_score=" << stats.totalScore
      << " mean_score=" << stats.mean << " median_score=" << stats.median
      << " max_score=" << stats.maxScore;
  return out.str();
}
