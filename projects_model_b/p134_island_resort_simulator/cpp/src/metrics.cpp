#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

i64 mean(const vector<i64> &values) {
  if (values.empty()) return 0;
  i64 total = 0;
  for (i64 value : values) total += value;
  return total / static_cast<i64>(values.size());
}

i64 median(const vector<i64> &values) {
  if (values.empty()) return 0;
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  size_t middle = ordered.size() / 2;
  if (ordered.size() % 2) return ordered[middle];
  return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile(const vector<i64> &values, i64 percent) {
  if (values.empty()) return 0;
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  size_t index = static_cast<size_t>((static_cast<i64>(ordered.size()) - 1) * percent / 100);
  return ordered[index];
}

i64 outliers(const vector<i64> &values) {
  i64 center = mean(values), count = 0;
  for (i64 value : values) if (abs(value - center) > 250) count += 1;
  return count;
}

string formatStats(const vector<Facility> &facilities) {
  vector<i64> appeals, capacities;
  i64 cost = 0, capacity = 0;
  for (const Facility &item : facilities) {
    appeals.push_back(item.appeal); capacities.push_back(item.capacity);
    cost += item.cost; capacity += item.capacity;
  }
  string top = "-";
  if (!facilities.empty()) {
    vector<Facility> ordered = facilities;
    sort(ordered.begin(), ordered.end(), [](const Facility &left, const Facility &right) {
      if (left.appeal != right.appeal) return left.appeal > right.appeal;
      return left.fid < right.fid;
    });
    top = ordered.front().fid;
  }
  i64 low = 0, high = 0;
  if (!appeals.empty()) {
    low = *min_element(appeals.begin(), appeals.end());
    high = *max_element(appeals.begin(), appeals.end());
  }
  return "STATS count=" + to_string(facilities.size()) + " capacity=" + to_string(capacity) + " appeal_mean=" + to_string(mean(appeals)) + " appeal_median=" + to_string(median(appeals)) + " appeal_p90=" + to_string(percentile(appeals, 90)) + " appeal_min=" + to_string(low) + " appeal_max=" + to_string(high) + " outliers=" + to_string(outliers(appeals)) + " cost_total=" + to_string(cost) + " top_id=" + top;
}
}
