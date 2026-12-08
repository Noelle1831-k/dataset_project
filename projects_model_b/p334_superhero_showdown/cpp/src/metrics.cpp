#include "common.hpp"

namespace engine {

Stats met_summarize(const std::vector<i64>& damages) {
  Stats stats;
  if (damages.empty()) {
    return stats;
  }
  std::vector<i64> ordered = damages;
  std::sort(ordered.begin(), ordered.end());
  i64 total = 0;
  for (std::size_t i = 0; i < ordered.size(); ++i) {
    total += ordered[i];
  }
  const i64 count = static_cast<i64>(ordered.size());
  stats.count = count;
  stats.total = total;
  stats.mean = total / count;
  stats.median = ordered[static_cast<std::size_t>((count - 1) / 2)];
  stats.p90 = ordered[static_cast<std::size_t>((9 * (count - 1)) / 10)];
  stats.maxValue = ordered[ordered.size() - 1];
  return stats;
}

std::string met_report(const Registry& registry, const Journal& journal) {
  const Stats stats = met_summarize(journal.damages);
  return "OK REPORT heroes=" + std::to_string(reg_heroCount(registry))
      + " villains=" + std::to_string(reg_villainCount(registry))
      + " strikes=" + std::to_string(stats.count)
      + " damage=" + std::to_string(stats.total)
      + " mean=" + std::to_string(stats.mean)
      + " median=" + std::to_string(stats.median)
      + " p90=" + std::to_string(stats.p90)
      + " defeated=" + std::to_string(reg_defeatedCount(registry));
}

std::string met_villain(const Villain& villain) {
  return "OK REPORT vid=" + villain.vid
      + " hp=" + std::to_string(villain.hp)
      + " armor=" + std::to_string(villain.armor)
      + " threat=" + std::to_string(villain.threat)
      + " strikes=" + std::to_string(villain.strikes)
      + " damage=" + std::to_string(villain.totalDamage)
      + " defeated=" + std::to_string(dom_villainDefeated(villain) ? 1 : 0);
}

std::vector<std::string> met_leaderboard(const std::vector<const Hero*>& heroes) {
  std::vector<std::string> lines;
  lines.push_back("OK LEADERBOARD n=" + std::to_string(static_cast<i64>(heroes.size())));
  for (std::size_t i = 0; i < heroes.size(); ++i) {
    const Hero& hero = *heroes[i];
    lines.push_back("RANK rank=" + std::to_string(static_cast<i64>(i + 1))
                    + " hid=" + hero.hid
                    + " name=" + hero.name
                    + " damage=" + std::to_string(hero.totalDamage)
                    + " strikes=" + std::to_string(hero.strikes)
                    + " energy=" + std::to_string(hero.energy));
  }
  return lines;
}

}  // namespace engine
