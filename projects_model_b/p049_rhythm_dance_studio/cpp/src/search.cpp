#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static bool rankLess(const DanceClass& left, const DanceClass& right) {
  i64 leftScore = left.score();
  i64 rightScore = right.score();
  if (leftScore != rightScore) {
    return leftScore > rightScore;
  }
  if (left.enrolled != right.enrolled) {
    return left.enrolled > right.enrolled;
  }
  return left.cid < right.cid;
}

vector<DanceClass> filterClasses(const vector<DanceClass>& items, const string& style,
                                 i64 minLevel, i64 maxFee) {
  vector<DanceClass> hits;
  for (const DanceClass& item : items) {
    if (style != "*" && item.style != style) {
      continue;
    }
    if (item.level < minLevel) {
      continue;
    }
    if (item.fee > maxFee) {
      continue;
    }
    hits.push_back(item);
  }
  sort(hits.begin(), hits.end(), rankLess);
  return hits;
}

vector<DanceClass> leaderboard(const vector<DanceClass>& items, int top) {
  vector<DanceClass> ranked = items;
  sort(ranked.begin(), ranked.end(), rankLess);
  if (static_cast<int>(ranked.size()) > top) {
    ranked.resize(static_cast<size_t>(top));
  }
  return ranked;
}
}  // namespace engine
