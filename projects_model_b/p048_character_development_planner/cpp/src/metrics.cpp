#include "common.hpp"

using namespace std;

namespace engine {

i64 mean_of(const vector<i64> &values) {
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 median_of(const vector<i64> &ordered) {
  if (ordered.empty()) {
    return 0;
  }
  size_t middle = ordered.size() / 2;
  if (ordered.size() % 2 == 1) {
    return ordered[middle];
  }
  return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile_of(const vector<i64> &ordered, i64 pct) {
  if (ordered.empty()) {
    return 0;
  }
  size_t index = static_cast<size_t>(((static_cast<i64>(ordered.size()) - 1) * pct) / 100);
  return ordered[index];
}

i64 outlier_count(const vector<i64> &values, i64 mean) {
  i64 total = 0;
  for (i64 value : values) {
    if (value * 100 > mean * 200) {
      total += 1;
    }
  }
  return total;
}

Stats summarize(const vector<i64> &values) {
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  Stats stats;
  stats.count = static_cast<i64>(ordered.size());
  stats.mean = mean_of(ordered);
  stats.median = median_of(ordered);
  stats.p90 = percentile_of(ordered, 90);
  stats.min = ordered.empty() ? 0 : ordered.front();
  stats.max = ordered.empty() ? 0 : ordered.back();
  stats.outliers = outlier_count(ordered, stats.mean);
  return stats;
}

vector<string> render_filter(const FilterResult &result) {
  vector<string> lines;
  lines.push_back("OK FILTER n=" + to_string(result.rows.size()));
  for (const Character *hero : result.rows) {
    lines.push_back("ROW id=" + hero->cid + " name=" + hero->name + " role=" + hero->role +
                    " lvl=" + to_string(hero->lvl) + " power=" + to_string(hero->power()));
  }
  return lines;
}

vector<string> render_leaderboard(const RankResult &result) {
  vector<string> lines;
  lines.push_back("OK LEADERBOARD metric=" + result.metric +
                  " n=" + to_string(result.ranked.size()));
  i64 place = 1;
  for (const RankEntry &entry : result.ranked) {
    lines.push_back("RANK r=" + to_string(place) + " id=" + entry.id +
                    " value=" + to_string(entry.value));
    place += 1;
  }
  return lines;
}

vector<string> render_report(const Registry &registry, const FieldMap &fields) {
  require_keys(fields, {"ID"});
  vector<string> lines;
  if (fields.count("ID") > 0) {
    string cid = read_word(fields, "ID", 1, 8);
    auto it = registry.items.find(cid);
    if (it == registry.items.end()) {
      throw Fault{"NOT_FOUND"};
    }
    const Character &hero = it->second;
    i64 bonus = hero.lvl * 5 + hero.xp / 100;
    i64 weighted = hero.power() - bonus;
    lines.push_back("OK REPORT id=" + hero.cid);
    lines.push_back("CHAR name=" + hero.name + " role=" + hero.role +
                    " lvl=" + to_string(hero.lvl) + " xp=" + to_string(hero.xp) +
                    " attr=" + to_string(hero.attr) + " skill=" + to_string(hero.skill) +
                    " pool=" + to_string(hero.pool));
    lines.push_back("POWER total=" + to_string(hero.power()) +
                    " weighted=" + to_string(weighted) + " bonus=" + to_string(bonus) +
                    " tier=" + tier_of(hero.power()));
    return lines;
  }
  const vector<const Character *> ordered = registry.ordered();
  vector<i64> powers;
  for (const Character *hero : ordered) {
    powers.push_back(hero->power());
  }
  Stats stats = summarize(powers);
  lines.push_back("OK REPORT count=" + to_string(ordered.size()) +
                  " mutations=" + to_string(registry.mutations));
  lines.push_back("STAT count=" + to_string(stats.count) + " mean=" + to_string(stats.mean) +
                  " median=" + to_string(stats.median) + " p90=" + to_string(stats.p90) +
                  " min=" + to_string(stats.min) + " max=" + to_string(stats.max) +
                  " outliers=" + to_string(stats.outliers));
  for (const string &role : registry.roles_present()) {
    const vector<const Character *> members = registry.members_of(role);
    i64 power_sum = 0;
    for (const Character *hero : members) {
      power_sum += hero->power();
    }
    lines.push_back("ROLE role=" + role + " n=" + to_string(members.size()) +
                    " power_sum=" + to_string(power_sum));
  }
  return lines;
}

} // namespace engine
