#include "common.hpp"

using namespace std;

namespace engine {

i64 measure(const Character &hero, const std::string &metric) {
  if (metric == "power") {
    return hero.power();
  }
  if (metric == "attr") {
    return hero.attr;
  }
  if (metric == "skill") {
    return hero.skill;
  }
  if (metric == "level") {
    return hero.lvl;
  }
  throw Fault{"BAD_METRIC"};
}

FilterResult apply_filter(const Registry &registry, const FieldMap &fields) {
  require_keys(fields, {"ROLE", "MINLVL", "MAXLVL", "MINPOWER"});
  FilterResult result;
  if (fields.count("ROLE") > 0) {
    result.has_role = true;
    result.role = read_enum(fields, "ROLE", role_names(), "BAD_ROLE");
  }
  i64 low = read_int(fields, "MINLVL", LVL_LOW, LVL_HIGH, false, LVL_LOW);
  i64 high = read_int(fields, "MAXLVL", LVL_LOW, LVL_HIGH, false, LVL_HIGH);
  i64 floor = read_int(fields, "MINPOWER", 0, MAX_POWER_ARG, false, 0);
  if (low > high) {
    throw Fault{"RANGE"};
  }
  for (const Character *hero : registry.ordered()) {
    if (result.has_role && hero->role != result.role) {
      continue;
    }
    if (hero->lvl < low || hero->lvl > high) {
      continue;
    }
    if (hero->power() < floor) {
      continue;
    }
    result.rows.push_back(hero);
  }
  return result;
}

RankResult rank_top(const Registry &registry, const FieldMap &fields) {
  require_keys(fields, {"METRIC", "K"});
  vector<string> metrics{"power", "attr", "skill", "level"};
  RankResult result;
  result.metric = read_enum(fields, "METRIC", metrics, "BAD_METRIC");
  i64 limit = read_int(fields, "K", 1, 20, false, 3);
  for (const auto &entry : registry.items) {
    RankEntry row;
    row.id = entry.second.cid;
    row.value = measure(entry.second, result.metric);
    result.ranked.push_back(row);
  }
  result.total = result.ranked.size();
  sort(result.ranked.begin(), result.ranked.end(),
       [](const RankEntry &left, const RankEntry &right) {
         if (left.value != right.value) {
           return left.value > right.value;
         }
         return left.id < right.id;
       });
  if (static_cast<size_t>(limit) < result.ranked.size()) {
    result.ranked.resize(static_cast<size_t>(limit));
  }
  return result;
}

i64 scan_window(const std::vector<const Character *> &rows, i64 low, i64 high) {
  i64 total = 0;
  for (const Character *hero : rows) {
    i64 value = hero->power();
    if (value >= low && value <= high) {
      total += 1;
    }
  }
  return total;
}

std::string first_missing(const std::vector<const Character *> &rows,
                          const std::string &metric, i64 limit) {
  for (const Character *hero : rows) {
    if (measure(*hero, metric) < limit) {
      return hero->cid;
    }
  }
  return std::string();
}

} // namespace engine
