#include "common.hpp"
using namespace std;
using namespace engine;

MetricsCalculator::MetricsCalculator(const Registry& source) : registry(source) {}

vector<i64> MetricsCalculator::garrisonValues() const {
  vector<i64> values;
  for (const Province& province : registry.ordered()) {
    values.push_back(province.garrison);
  }
  sort(values.begin(), values.end());
  return values;
}

static i64 lowerMedian(const vector<i64>& values) {
  return values[(values.size() - 1) / 2];
}

static i64 p90Value(const vector<i64>& values) {
  return values[((values.size() - 1) * 9) / 10];
}

vector<string> MetricsCalculator::render(
    const vector<Province>& ranked) const {
  vector<i64> values = garrisonValues();
  Totals total = registry.totals();
  size_t count = values.size();
  i64 mean = count == 0 ? 0 : total.garrison / static_cast<i64>(count);
  i64 median = count == 0 ? 0 : lowerMedian(values);
  i64 p90 = count == 0 ? 0 : p90Value(values);
  vector<string> lines;
  lines.push_back("TOTAL " + to_string(count));
  lines.push_back("SUM garrison=" + to_string(total.garrison) +
                  " resource=" + to_string(total.resource) +
                  " tech=" + to_string(total.tech));
  lines.push_back("MEAN garrison=" + to_string(mean));
  lines.push_back("MEDIAN garrison=" + to_string(median));
  lines.push_back("P90 garrison=" + to_string(p90));
  array<array<i64, 2>, 3> rollup = registry.ownerRollup();
  vector<i64> owners;
  for (i64 owner = 0; owner < 3; ++owner) {
    if (rollup[owner][0] > 0) {
      owners.push_back(owner);
    }
  }
  lines.push_back("OWNERS " + to_string(owners.size()));
  for (i64 owner : owners) {
    lines.push_back("OWNER " + to_string(owner) + " " +
                    to_string(rollup[owner][0]) + " " +
                    to_string(rollup[owner][1]));
  }
  for (size_t index = 0; index < ranked.size(); ++index) {
    lines.push_back("TOP " + to_string(index + 1) + " " +
                    to_string(ranked[index].pid) + " " +
                    to_string(ranked[index].score()));
  }
  return lines;
}
