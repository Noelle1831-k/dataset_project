#include "common.hpp"

using namespace std;

namespace engine {

namespace {

vector<i64> score_vector(const vector<Entity*>& rows) {
  vector<i64> values;
  values.reserve(rows.size());
  for (const Entity* entity : rows) {
    values.push_back(entity->score());
  }
  sort(values.begin(), values.end());
  return values;
}

i64 mean_of(const vector<i64>& values) {
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 median_of(const vector<i64>& values) {
  if (values.empty()) {
    return 0;
  }
  const size_t middle = values.size() / 2;
  if (values.size() % 2 == 1) {
    return values[middle];
  }
  return (values[middle - 1] + values[middle]) / 2;
}

i64 p90_of(const vector<i64>& values) {
  if (values.empty()) {
    return 0;
  }
  const size_t index = ((values.size() - 1) * 9) / 10;
  return values[index];
}

}  // namespace

string met_report(const vector<Entity*>& rows, const string& scope) {
  const vector<i64> values = score_vector(rows);
  const i64 mean = mean_of(values);
  const i64 median = median_of(values);
  const i64 p90 = p90_of(values);
  i64 outliers = 0;
  for (i64 value : values) {
    if (value > mean + kOutlierDelta) {
      ++outliers;
    }
  }
  i64 total_bytes = 0;
  for (const Entity* entity : rows) {
    total_bytes += entity->nbytes;
  }
  return "OK REPORT scope=" + scope + " count=" + to_string(static_cast<i64>(values.size())) +
         " mean=" + to_string(mean) + " median=" + to_string(median) + " p90=" +
         to_string(p90) + " outliers=" + to_string(outliers) + " bytes=" +
         to_string(total_bytes);
}

}  // namespace engine
