#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static i64 nearestRank(const vector<i64>& sorted, i64 pct) {
  i64 size = static_cast<i64>(sorted.size());
  if (size == 0) {
    return 0;
  }
  i64 index = (pct * size + 99) / 100 - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= size) {
    index = size - 1;
  }
  return sorted[static_cast<size_t>(index)];
}

Stats analyze(const vector<DanceClass>& items) {
  Stats stats;
  stats.n = static_cast<i64>(items.size());
  if (stats.n == 0) {
    return stats;
  }
  vector<i64> fees;
  fees.reserve(items.size());
  i64 totalFee = 0;
  for (const DanceClass& item : items) {
    fees.push_back(item.fee);
    totalFee += item.fee;
    stats.enrolled += item.enrolled;
    stats.scoreTotal += item.score();
    if (item.status() == "HOT") {
      stats.hot += 1;
    }
  }
  sort(fees.begin(), fees.end());
  stats.meanFee = totalFee / stats.n;
  stats.medianFee = fees[static_cast<size_t>((stats.n - 1) / 2)];
  stats.p95Fee = nearestRank(fees, 95);
  i64 limit = 2 * stats.meanFee;
  for (i64 value : fees) {
    if (value > limit) {
      stats.outliers += 1;
    }
  }
  return stats;
}

string formatClass(const DanceClass& item) {
  return "CLASS id=" + item.cid + " style=" + item.style +
         " level=" + to_string(item.level) + " fee=" + to_string(item.fee) +
         " enrolled=" + to_string(item.enrolled) + " rating=" + to_string(item.rating) +
         " score=" + to_string(item.score()) + " status=" + item.status();
}

string formatRank(int pos, const DanceClass& item) {
  return "RANK pos=" + to_string(pos) + " id=" + item.cid +
         " score=" + to_string(item.score());
}

string formatReport(const Stats& stats) {
  return "OK REPORT n=" + to_string(stats.n) + " enrolled=" + to_string(stats.enrolled) +
         " mean_fee=" + to_string(stats.meanFee) +
         " median_fee=" + to_string(stats.medianFee) +
         " p95_fee=" + to_string(stats.p95Fee) +
         " outliers=" + to_string(stats.outliers) +
         " score_total=" + to_string(stats.scoreTotal) + " hot=" + to_string(stats.hot);
}
}  // namespace engine
