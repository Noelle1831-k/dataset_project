#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine::srch {
static bool matches(const Strategy &strategy, const FilterSpec &spec) {
  if (spec.hasArchetype && strategy.archetype != spec.archetype) return false;
  return strategy.score >= spec.minScore;
}

vector<Strategy> filter(const vector<Strategy> &items, const FilterSpec &spec) {
  vector<Strategy> rows;
  for (const Strategy &strategy : items) {
    if (matches(strategy, spec)) rows.push_back(strategy);
  }
  if (spec.sort == "id") {
    sort(rows.begin(), rows.end(), [](const Strategy &left, const Strategy &right) {
      return left.ident < right.ident;
    });
  } else {
    sort(rows.begin(), rows.end(), [](const Strategy &left, const Strategy &right) {
      if (left.score != right.score) return left.score > right.score;
      return left.ident < right.ident;
    });
  }
  if (static_cast<i64>(rows.size()) > spec.limit) rows.resize(static_cast<size_t>(spec.limit));
  return rows;
}
}
