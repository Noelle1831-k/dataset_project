#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 ID_MIN = 1;
constexpr i64 ID_MAX = 99999;
constexpr i64 GARRISON_MAX = 1000000;
constexpr i64 RESOURCE_MAX = 1000000;
constexpr i64 TECH_MAX = 5000;
constexpr i64 OWNER_MAX = 2;
constexpr i64 TROOP_MIN = 1;
constexpr i64 TROOP_MAX = 200000;

class LexError : public std::exception {
 public:
  std::string code;
  explicit LexError(const std::string& value) : code(value) {}
  const char* what() const noexcept override { return code.c_str(); }
};

class DomainError : public std::exception {
 public:
  std::string code;
  explicit DomainError(const std::string& value) : code(value) {}
  const char* what() const noexcept override { return code.c_str(); }
};

struct Province {
  i64 pid = 0;
  std::string terrain;
  i64 owner = 0;
  i64 garrison = 0;
  i64 resource = 0;
  i64 tech = 0;
  i64 score() const;
  Province clone() const;
};

struct Totals {
  i64 garrison = 0;
  i64 resource = 0;
  i64 tech = 0;
};

struct Registry {
  std::map<i64, Province> items;
  bool has(i64 pid) const;
  void add(const Province& province);
  Province& require(i64 pid);
  std::vector<Province> ordered() const;
  std::vector<Province> capture() const;
  void restore(const std::vector<Province>& snapshot);
  std::array<std::array<i64, 2>, 3> ownerRollup() const;
  Totals totals() const;
};

using Snapshot = std::vector<Province>;

struct Journal {
  std::deque<Snapshot> snapshots;
  void record(const Registry& registry);
  i64 rollback(Registry& registry, i64 steps);
  std::size_t depth() const;
};

struct OperationEngine {
  Registry& registry;
  Journal& journal;
  OperationEngine(Registry& target, Journal& history);
  std::string addProvince(const std::vector<std::string>& args);
  std::string muster(const std::vector<std::string>& args);
  std::string march(const std::vector<std::string>& args);
};

struct FilterSpec {
  bool has_owner = false;
  bool has_terrain = false;
  bool has_min_garrison = false;
  bool has_max_garrison = false;
  bool has_min_resource = false;
  bool has_max_resource = false;
  bool has_min_tech = false;
  bool has_max_tech = false;
  i64 owner = 0;
  std::string terrain;
  i64 min_garrison = 0;
  i64 max_garrison = 0;
  i64 min_resource = 0;
  i64 max_resource = 0;
  i64 min_tech = 0;
  i64 max_tech = 0;
};

std::vector<std::string> tokenize(const std::string& raw);
std::string commandOf(const std::vector<std::string>& tokens);
void requireArity(const std::vector<std::string>& args, std::size_t count);
i64 decodeInt(const std::string& token);
i64 boundedInt(const std::string& token, i64 low, i64 high);
std::pair<std::string, std::string> splitPair(const std::string& token);

std::string decodeTerrain(const std::string& token);
Province buildProvince(i64 pid, const std::string& terrain, i64 garrison,
                       i64 resource, i64 tech, i64 owner);
i64 terrainMultiplier(const std::string& terrain);
void ensureTroops(i64 troops);

FilterSpec decodeFilter(const std::vector<std::string>& tokens);
bool matches(const Province& province, const FilterSpec& spec);
std::vector<Province> filterProvinces(const Registry& registry,
                                      const FilterSpec& spec);
std::vector<std::string> renderFilter(const Registry& registry,
                                      const std::vector<std::string>& tokens);
std::vector<Province> topProvinces(const Registry& registry, i64 limit);

struct MetricsCalculator {
  const Registry& registry;
  explicit MetricsCalculator(const Registry& source);
  std::vector<i64> garrisonValues() const;
  std::vector<std::string> render(const std::vector<Province>& ranked) const;
};

std::vector<std::string> dispatch(const std::vector<std::string>& tokens,
                                  Registry& registry,
                                  OperationEngine& engine,
                                  Journal& journal);
int run();

}  // namespace engine
