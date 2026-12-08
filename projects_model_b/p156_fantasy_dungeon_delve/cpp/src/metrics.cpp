#include "common.hpp"

namespace engine {
using namespace std;

Rollup met_rollup(const Dungeon &dungeon) {
  Rollup info;
  info.depth = static_cast<i64>(dungeon.depth);
  vector<RoomRef> rooms = srch_filled(dungeon);
  info.filled = static_cast<i64>(rooms.size());
  for (const RoomRef &row : rooms) {
    info.threatSum += row.second->threat;
    info.rewardSum += row.second->reward;
  }
  if (info.filled > 0) {
    info.threatAvg = info.threatSum / info.filled;
    info.rewardAvg = info.rewardSum / info.filled;
  }
  return info;
}

i64 met_balance_bp(i64 threatSum, i64 rewardSum) {
  i64 total = threatSum + rewardSum;
  if (total == 0) {
    return 0;
  }
  return threatSum * 10000 / total;
}

i64 met_risky(const Dungeon &dungeon, i64 threshold) {
  return static_cast<i64>(srch_filter(dungeon, threshold, kMaxReward).size());
}

i64 met_mean(const vector<i64> &scores) {
  i64 total = 0;
  i64 count = 0;
  for (i64 value : scores) {
    total += value;
    count += 1;
  }
  if (count == 0) {
    return 0;
  }
  return total / count;
}

i64 met_median(vector<i64> scores) {
  if (scores.empty()) {
    return 0;
  }
  sort(scores.begin(), scores.end());
  size_t n = scores.size();
  size_t mid = n / 2;
  if (n % 2 == 1) {
    return scores[mid];
  }
  return (scores[mid - 1] + scores[mid]) / 2;
}

string met_fmt_state(const Dungeon &dungeon) {
  string line = "STATE " + dungeon.ident;
  line += " depth=" + to_string(static_cast<i64>(dungeon.depth));
  line += " gold=" + to_string(dungeon.gold);
  line += " runs=" + to_string(dungeon.runs);
  line += " score=" + to_string(dungeon.lastScore);
  line += " cleared=" + to_string(dungeon.totalCleared);
  line += " filled=" + to_string(dungeon.filledCount());
  return line;
}

string met_fmt_stats(i64 dungeons, i64 runs, i64 cleared, const string &best,
                     i64 bestScore, i64 mean, i64 median) {
  string line = "STATS dungeons=" + to_string(dungeons);
  line += " runs=" + to_string(runs);
  line += " cleared=" + to_string(cleared);
  line += " best=" + best;
  line += " best_score=" + to_string(bestScore);
  line += " mean=" + to_string(mean);
  line += " median=" + to_string(median);
  return line;
}

}  // namespace engine
