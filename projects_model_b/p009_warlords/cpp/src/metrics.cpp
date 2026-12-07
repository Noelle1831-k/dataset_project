#include "common.hpp"
using namespace std;
using namespace engine;

Metrics engine::evaluateMetrics(const vector<Warlord>& entities) {
  const vector<i64> values = sortedPowers(entities);
  Metrics metrics;
  metrics.total = static_cast<i64>(values.size());
  if (values.empty()) {
    return metrics;
  }
  i64 total = 0;
  for (const i64 value : values) {
    total += value;
  }
  metrics.mean = total / metrics.total;
  const size_t middle = values.size() / 2;
  if (values.size() % 2 == 1) {
    metrics.median = values[middle];
  } else {
    metrics.median = (values[middle - 1] + values[middle]) / 2;
  }
  metrics.top = values.back();
  return metrics;
}

vector<string> engine::renderFilter(const vector<Warlord>& rows) {
  vector<string> lines;
  lines.push_back("OK FILTER count=" + to_string(rows.size()));
  for (const Warlord& entity : rows) {
    ostringstream line;
    line << "ROW id=" << entity.ident << " name=" << entity.name
         << " terrain=" << terrainName(entity.terrain)
         << " power=" << entity.power() << " troops=" << entity.troops
         << " gold=" << entity.gold;
    lines.push_back(line.str());
  }
  return lines;
}

vector<string> engine::renderLeaderboard(const vector<Warlord>& rows,
                                         const vector<Warlord>& active) {
  const Metrics stats = evaluateMetrics(active);
  vector<string> lines;
  lines.push_back("OK LEADERBOARD count=" + to_string(rows.size()));
  int position = 1;
  for (const Warlord& entity : rows) {
    ostringstream line;
    line << "RANK pos=" << position << " id=" << entity.ident
         << " name=" << entity.name << " power=" << entity.power()
         << " troops=" << entity.troops << " gold=" << entity.gold;
    lines.push_back(line.str());
    position += 1;
  }
  ostringstream summary;
  summary << "SUMMARY total=" << stats.total << " mean_power=" << stats.mean
          << " median_power=" << stats.median << " top_power=" << stats.top;
  lines.push_back(summary.str());
  return lines;
}
