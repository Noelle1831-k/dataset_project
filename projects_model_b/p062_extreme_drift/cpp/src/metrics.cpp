#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::percentile90(const vector<i64> &values) {
  if (values.empty()) {
    return 0;
  }
  const i64 count = static_cast<i64>(values.size());
  i64 index = (count * 90) / 100;
  if (index >= count) {
    index = count - 1;
  }
  return values[static_cast<size_t>(index)];
}

i64 engine::median_of(const vector<i64> &values) {
  if (values.empty()) {
    return 0;
  }
  const size_t count = values.size();
  const size_t half = count / 2;
  if (count % 2 == 1) {
    return values[half];
  }
  return (values[half - 1] + values[half]) / 2;
}

i64 engine::evaluate_mean(const vector<DriftDriver> &drivers) {
  if (drivers.empty()) {
    return 0;
  }
  i64 total = 0;
  for (const DriftDriver &driver : drivers) {
    total += driver.total;
  }
  return total / static_cast<i64>(drivers.size());
}

string engine::render_stats(const vector<DriftDriver> &drivers) {
  vector<i64> totals;
  i64 runs = 0;
  i64 total = 0;
  i64 spins = 0;
  for (const DriftDriver &driver : drivers) {
    totals.push_back(driver.total);
    runs += driver.runs;
    total += driver.total;
    spins += driver.spins;
  }
  sort(totals.begin(), totals.end());
  const i64 mean = evaluate_mean(drivers);
  const i64 median = median_of(totals);
  const i64 p90 = percentile90(totals);
  const i64 outliers = count_below(drivers, mean / 2);
  return "STATS drivers=" + to_string(drivers.size()) + " runs=" + to_string(runs) +
         " total=" + to_string(total) + " mean=" + to_string(mean) +
         " median=" + to_string(median) + " p90=" + to_string(p90) +
         " outliers=" + to_string(outliers) + " spins=" + to_string(spins);
}
