#include "common.hpp"

namespace engine {
using namespace std;

static i64 resOf(const Resources &res, const string &key) {
  if (key == "food") {
    return res.food;
  }
  if (key == "wood") {
    return res.wood;
  }
  if (key == "stone") {
    return res.stone;
  }
  return res.gold;
}

Metrics metricsRollup(const vector<i64> &values) {
  Metrics stats;
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  stats.count = static_cast<int>(ordered.size());
  if (ordered.empty()) {
    return stats;
  }
  for (i64 value : ordered) {
    stats.sum += value;
  }
  stats.mean = stats.sum / stats.count;
  int n = stats.count;
  int mid = n / 2;
  if (n % 2 == 1) {
    stats.median = ordered[static_cast<size_t>(mid)];
  } else {
    stats.median = (ordered[static_cast<size_t>(mid - 1)] + ordered[static_cast<size_t>(mid)]) / 2;
  }
  stats.min = ordered.front();
  stats.max = ordered.back();
  i64 rank = (95LL * n + 99) / 100 - 1;
  if (rank < 0) {
    rank = 0;
  }
  if (rank > n - 1) {
    rank = n - 1;
  }
  stats.p95 = ordered[static_cast<size_t>(rank)];
  return stats;
}

vector<string> metricsReport(const State &state, const vector<Structure> &items) {
  vector<i64> values;
  i64 levelSum = 0;
  i64 valueSum = 0;
  for (const Structure &st : items) {
    values.push_back(domOutputTotal(st, state.era));
    levelSum += st.level;
    valueSum += domStructureValue(st);
  }
  Metrics stats = metricsRollup(values);
  string head = "REPORT turn=" + to_string(state.turn) + " era=" + eraName(state.era) +
                " structures=" + to_string(items.size()) +
                " population=" + to_string(domPopulation(items)) +
                " happiness=" + to_string(state.happiness) +
                " score=" + to_string(domCivScore(items, state));
  for (const string &key : resKeys()) {
    head += " " + key + "=" + to_string(resOf(state.res, key));
  }
  string metric = "METRIC count=" + to_string(stats.count) + " output_sum=" + to_string(stats.sum) +
                  " output_mean=" + to_string(stats.mean) +
                  " output_median=" + to_string(stats.median) +
                  " output_min=" + to_string(stats.min) +
                  " output_max=" + to_string(stats.max) +
                  " output_p95=" + to_string(stats.p95) + " level_sum=" + to_string(levelSum) +
                  " value_sum=" + to_string(valueSum);
  vector<string> lines;
  lines.push_back(head);
  lines.push_back(metric);
  return lines;
}

}  // namespace engine
