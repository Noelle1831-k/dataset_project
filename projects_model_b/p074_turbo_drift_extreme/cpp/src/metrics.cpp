#include "common.hpp"

using namespace std;
using namespace engine;

i64 MetricsCalculator::percentile(const vector<i64>& sortedValues, i64 basis) {
  if (sortedValues.empty()) return 0;
  i64 span = static_cast<i64>(sortedValues.size()) - 1;
  size_t index = static_cast<size_t>((span * basis) / 100);
  return sortedValues[index];
}

Stats MetricsCalculator::evaluate(const vector<Driver>& drivers) {
  vector<i64> scores;
  Stats stats;
  for (const Driver& driver : drivers) {
    scores.push_back(driver.best);
    stats.runs += driver.runs;
  }
  sort(scores.begin(), scores.end());
  stats.drivers = static_cast<i64>(drivers.size());
  if (scores.empty()) return stats;
  i64 total = 0;
  for (i64 score : scores) total += score;
  size_t middle = scores.size() / 2;
  if (scores.size() % 2 == 1) {
    stats.median = scores[middle];
  } else {
    stats.median = (scores[middle - 1] + scores[middle]) / 2;
  }
  stats.mean = total / stats.drivers;
  stats.p90 = percentile(scores, 90);
  stats.max = scores.back();
  return stats;
}

string MetricsCalculator::formatStats(const Stats& stats) {
  return "OK STATS drivers=" + to_string(stats.drivers) +
         " runs=" + to_string(stats.runs) + " mean=" + to_string(stats.mean) +
         " median=" + to_string(stats.median) + " p90=" + to_string(stats.p90) +
         " max=" + to_string(stats.max);
}

string MetricsCalculator::formatItem(const Driver& driver) {
  return "ITEM " + driver.ident + " " + to_string(driver.best) + " " + driver.car;
}

string MetricsCalculator::formatRank(size_t position, const Driver& driver) {
  return "RANK " + to_string(position) + " " + driver.ident + " " +
         to_string(driver.best) + " " + driver.car;
}
