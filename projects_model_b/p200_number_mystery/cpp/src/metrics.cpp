#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::calculate_metrics(const vector<i64>& values, i64 target) {
  Stats stats;
  stats.count = static_cast<i64>(values.size());
  if (values.empty()) {
    return stats;
  }
  vector<i64> ordered = values;
  std::sort(ordered.begin(), ordered.end());
  for (i64 value : ordered) {
    stats.sum += value;
  }
  stats.min = ordered.front();
  stats.max = ordered.back();
  stats.mean = floor_div(stats.sum, stats.count);
  const size_t middle = ordered.size() / 2;
  if (ordered.size() % 2 == 1) {
    stats.median = ordered[middle];
  } else {
    stats.median = floor_div(ordered[middle - 1] + ordered[middle], 2);
  }
  const size_t low_index = static_cast<size_t>((stats.count - 1) * 25 / 100);
  const size_t high_index = static_cast<size_t>((stats.count - 1) * 75 / 100);
  stats.p25 = ordered[low_index];
  stats.p75 = ordered[high_index];
  const i64 iqr = stats.p75 - stats.p25;
  const i64 low_fence = stats.p25 - 2 * iqr;
  const i64 high_fence = stats.p75 + 2 * iqr;
  for (i64 value : ordered) {
    if (value < low_fence || value > high_fence) {
      stats.outliers += 1;
    }
    if (value == target) {
      stats.matched += 1;
    }
  }
  return stats;
}

string engine::format_entry(const Entry& entry) {
  return "ENTRY id=" + std::to_string(entry.ident) + " value=" + std::to_string(entry.value);
}

string engine::format_filter(i64 count, i64 sum, i64 top) {
  return "OK FILTER count=" + std::to_string(count) + " sum=" + std::to_string(sum)
    + " top=" + std::to_string(top);
}

string engine::format_report(const Stats& stats, i64 target, i64 passes,
                             i64 revision, bool alert) {
  string flag = alert ? "yes" : "no";
  return "OK REPORT count=" + std::to_string(stats.count)
    + " sum=" + std::to_string(stats.sum) + " min=" + std::to_string(stats.min)
    + " max=" + std::to_string(stats.max) + " mean=" + std::to_string(stats.mean)
    + " median=" + std::to_string(stats.median) + " p25=" + std::to_string(stats.p25)
    + " p75=" + std::to_string(stats.p75) + " outliers=" + std::to_string(stats.outliers)
    + " match=" + std::to_string(stats.matched) + " target=" + std::to_string(target)
    + " pass=" + std::to_string(passes) + " revision=" + std::to_string(revision)
    + " alert=" + flag;
}
