#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 percentileIndex(i64 size, i64 percentage) {
  i64 index = (size * percentage) / 100;
  if (index > size - 1) {
    return size - 1;
  }
  return index;
}

}  // namespace

Stats engine::summarise(const vector<i64> &times) {
  Stats stats;
  if (times.empty()) {
    return stats;
  }
  vector<i64> ordered = times;
  sort(ordered.begin(), ordered.end());
  const i64 size = static_cast<i64>(ordered.size());
  i64 total = 0;
  for (i64 value : ordered) {
    total += value;
  }
  stats.count = size;
  stats.avg = total / size;
  stats.median = ordered[static_cast<size_t>((size - 1) / 2)];
  stats.p90 = ordered[static_cast<size_t>(percentileIndex(size, 90))];
  stats.best = ordered[0];
  return stats;
}

vector<string> engine::formatReport(const Registry &registry) {
  vector<i64> times;
  for (const Lap &lap : registry.allLaps()) {
    times.push_back(lap.time);
  }
  const Stats stats = summarise(times);
  if (stats.count == 0) {
    return vector<string>();
  }
  const Counts counts = registry.counts();
  return {"REPORT cars=" + to_string(counts.cars) + " tracks=" + to_string(counts.tracks) +
          " laps=" + to_string(counts.laps) + " clean=" + to_string(counts.clean) +
          " avg=" + to_string(stats.avg) + " median=" + to_string(stats.median) +
          " p90=" + to_string(stats.p90) + " best=" + to_string(stats.best)};
}

string engine::formatForm(const string &carId, i64 score, const string &tier, i64 laps) {
  return "FORM car=" + carId + " score=" + to_string(score) + " tier=" + tier +
         " laps=" + to_string(laps);
}
