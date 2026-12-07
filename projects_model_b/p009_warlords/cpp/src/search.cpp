#include "common.hpp"
using namespace std;
using namespace engine;

vector<Warlord> engine::activeSorted(const Registry& registry) {
  vector<Warlord> rows = registry.active();
  sort(rows.begin(), rows.end(), [](const Warlord& left, const Warlord& right) {
    if (left.power() != right.power()) {
      return left.power() > right.power();
    }
    return left.ident < right.ident;
  });
  return rows;
}

vector<Warlord> engine::filterEntries(const Registry& registry, Terrain terrain,
                                     i64 minimumPower) {
  vector<Warlord> rows;
  for (const Warlord& entity : activeSorted(registry)) {
    if (entity.terrain == terrain && entity.power() >= minimumPower) {
      rows.push_back(entity);
    }
  }
  return rows;
}

vector<Warlord> engine::leaderboardEntries(const Registry& registry, int limit) {
  vector<Warlord> rows = activeSorted(registry);
  if (static_cast<int>(rows.size()) > limit) {
    rows.resize(static_cast<size_t>(limit));
  }
  return rows;
}

vector<i64> engine::sortedPowers(const vector<Warlord>& entities) {
  vector<i64> values;
  for (const Warlord& entity : entities) {
    values.push_back(entity.power());
  }
  sort(values.begin(), values.end());
  return values;
}
