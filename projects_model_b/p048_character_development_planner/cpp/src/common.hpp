#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 LVL_LOW = 1;
constexpr i64 LVL_HIGH = 60;
constexpr i64 XP_LOW = 0;
constexpr i64 XP_HIGH = 100000;
constexpr i64 ATTR_LOW = 0;
constexpr i64 ATTR_HIGH = 300;
constexpr i64 SKILL_LOW = 0;
constexpr i64 SKILL_HIGH = 300;
constexpr i64 POOL_BASE = 8;
constexpr i64 POOL_PER_LVL = 2;
constexpr i64 MAX_POWER_ARG = 10000;

struct Fault {
  std::string code;
};

struct Snapshot {
  i64 attr;
  i64 skill;
  i64 pool;
};

struct Character {
  std::string cid;
  std::string name;
  std::string role;
  i64 lvl = 0;
  i64 xp = 0;
  i64 attr = 0;
  i64 skill = 0;
  i64 pool = 0;

  i64 power() const;
  std::string tier() const;
  Snapshot snapshot() const;
  void restore(const Snapshot &snap);
};

using FieldMap = std::map<std::string, std::string>;

std::vector<std::string> split_line(const std::string &line);
FieldMap decode_fields(const std::vector<std::string> &tokens);
void require_keys(const FieldMap &fields, const std::vector<std::string> &allowed);
bool scan_int(const std::string &raw, i64 &out);
i64 read_int(const FieldMap &fields, const std::string &key, i64 low, i64 high,
             bool required = true, i64 fallback = 0);
std::string read_word(const FieldMap &fields, const std::string &key,
                      size_t low, size_t high);
std::string read_enum(const FieldMap &fields, const std::string &key,
                      const std::vector<std::string> &table,
                      const std::string &code);

std::vector<std::string> role_names();
std::vector<std::string> path_names();
bool role_weights(const std::string &role, i64 &attr_pct, i64 &skill_pct);
bool path_weights(const std::string &path, i64 &attr_pct, i64 &skill_pct);
i64 base_pool(i64 level);
i64 power_of(const std::string &role, i64 attr, i64 skill, i64 lvl, i64 xp);
std::string tier_of(i64 power);

class Registry {
public:
  std::map<std::string, Character> items;
  i64 mutations = 0;

  void add(const Character &hero);
  Character &get(const std::string &cid);
  void note_mutation();
  size_t size() const;
  std::vector<const Character *> ordered() const;
  std::vector<std::string> roles_present() const;
  std::vector<const Character *> members_of(const std::string &role) const;
};

class JournalLog {
public:
  std::map<std::string, std::vector<Snapshot>> stacks;

  void record(const std::string &cid, const Snapshot &snap);
  bool replay(const std::string &cid, Snapshot &out);
  size_t depth(const std::string &cid) const;
  size_t total_depth() const;
  std::string busiest() const;
};

class OperationEngine {
public:
  Registry registry;
  JournalLog journal;

  std::vector<std::string> handle_register(const FieldMap &fields);
  std::vector<std::string> handle_invest(const FieldMap &fields);
  std::vector<std::string> handle_plan(const FieldMap &fields);
  std::vector<std::string> handle_rollback(const FieldMap &fields);
};

struct FilterResult {
  bool has_role = false;
  std::string role;
  std::vector<const Character *> rows;
};

struct RankEntry {
  std::string id;
  i64 value = 0;
};

struct RankResult {
  std::string metric;
  std::vector<RankEntry> ranked;
  size_t total = 0;
};

i64 measure(const Character &hero, const std::string &metric);
FilterResult apply_filter(const Registry &registry, const FieldMap &fields);
RankResult rank_top(const Registry &registry, const FieldMap &fields);

struct Stats {
  i64 count = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 p90 = 0;
  i64 min = 0;
  i64 max = 0;
  i64 outliers = 0;
};

Stats summarize(const std::vector<i64> &values);
i64 mean_of(const std::vector<i64> &values);
i64 median_of(const std::vector<i64> &ordered);
i64 percentile_of(const std::vector<i64> &ordered, i64 pct);
i64 outlier_count(const std::vector<i64> &values, i64 mean);
std::vector<std::string> render_filter(const FilterResult &result);
std::vector<std::string> render_leaderboard(const RankResult &result);
std::vector<std::string> render_report(const Registry &registry, const FieldMap &fields);

} // namespace engine
