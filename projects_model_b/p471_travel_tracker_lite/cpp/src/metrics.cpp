#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::percentile(const vector<i64> &values, i64 pct) {
  if (values.empty()) {
    return 0;
  }
  size_t index = static_cast<size_t>((static_cast<i64>(values.size()) * pct) / 100);
  if (index >= values.size()) {
    index = values.size() - 1;
  }
  return values[index];
}

Stats engine::summarize(const Registry &registry) {
  vector<i64> scores;
  for (const Trip &trip : registry.all()) {
    scores.push_back(trip.score);
  }
  sort(scores.begin(), scores.end());
  Stats stats;
  stats.count = static_cast<i64>(scores.size());
  i64 total = 0;
  for (i64 value : scores) {
    total += value;
  }
  stats.scoreMean = stats.count > 0 ? total / stats.count : 0;
  if (stats.count % 2 == 1) {
    stats.scoreMedian = scores[static_cast<size_t>(stats.count / 2)];
  } else if (stats.count > 0) {
    stats.scoreMedian = (scores[static_cast<size_t>(stats.count / 2 - 1)] +
                         scores[static_cast<size_t>(stats.count / 2)]) / 2;
  }
  pair<i64, i64> sums = registry.totals();
  stats.daysTotal = sums.first;
  stats.budgetTotal = sums.second;
  stats.planned = registry.countMode(MODE_PLANNED);
  stats.past = registry.countMode(MODE_PAST);
  stats.scoreP90 = percentile(scores, 90);
  stats.scoreMax = scores.empty() ? 0 : scores.back();
  stats.scoreMin = scores.empty() ? 0 : scores.front();
  return stats;
}

string engine::renderReport(const Stats &stats) {
  return "REPORT count=" + to_string(stats.count) +
         " planned=" + to_string(stats.planned) +
         " past=" + to_string(stats.past) +
         " days_total=" + to_string(stats.daysTotal) +
         " budget_total=" + to_string(stats.budgetTotal) +
         " score_mean=" + to_string(stats.scoreMean) +
         " score_median=" + to_string(stats.scoreMedian) +
         " score_p90=" + to_string(stats.scoreP90) +
         " score_max=" + to_string(stats.scoreMax) +
         " score_min=" + to_string(stats.scoreMin);
}

string engine::renderRow(const Trip &trip) {
  return "ROW id=" + trip.tripId + " dest=" + trip.dest +
         " days=" + to_string(trip.days) + " budget=" + to_string(trip.budget) +
         " mode=" + trip.mode + " score=" + to_string(trip.score);
}
