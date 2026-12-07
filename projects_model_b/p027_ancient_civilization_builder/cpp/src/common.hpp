#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

struct CommandError {
  std::string code;
  explicit CommandError(std::string value) : code(std::move(value)) {}
};

constexpr i64 kResCap = 1000000000LL;
constexpr int kMaxStructures = 48;
constexpr int kMaxLevel = 9;

struct Resources {
  i64 food = 0;
  i64 wood = 0;
  i64 stone = 0;
  i64 gold = 0;
};

struct State {
  i64 turn = 0;
  int era = 1;
  Resources res;
  i64 happiness = 50;
};

struct Structure {
  std::string id;
  std::string type;
  int level = 1;
};

struct ParsedLine {
  std::string verb;
  std::map<std::string, std::string> fields;
};

struct Metrics {
  int count = 0;
  i64 sum = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 min = 0;
  i64 max = 0;
  i64 p95 = 0;
};

const std::vector<std::string> &resKeys();
const std::vector<std::string> &structTypes();
bool isStructType(const std::string &value);
std::string eraName(int era);
i64 clampValue(i64 value, i64 lo, i64 hi);

std::vector<std::string> lexTokenize(const std::string &line);
i64 lexParseInt(const std::string &text, i64 lo, i64 hi);
std::string lexParseIdent(const std::string &text);
std::map<std::string, std::string> lexSplitFields(const std::vector<std::string> &tokens);
ParsedLine lexParseLine(const std::string &line, const std::vector<std::string> &allowed,
                        const std::vector<std::string> &required);
void lexRequireChoice(const std::string &value, const std::vector<std::string> &choices);

State domNewState(int era, const Resources &res);
Structure domNewStructure(const std::string &id, const std::string &type, int level = 1);
Resources domBaseCost(const std::string &type);
Resources domScaledCost(const std::string &type, int multiplier);
Resources domProduction(const Structure &st, int era);
i64 domOutputTotal(const Structure &st, int era);
i64 domStructureValue(const Structure &st);
i64 domPopulation(const std::vector<Structure> &items);
i64 domHappiness(const std::vector<Structure> &items, int famine);
i64 domCivScore(const std::vector<Structure> &items, const State &state);
int domEraAfterScore(int era, i64 score);

class Registry {
 public:
  void add(const Structure &st);
  bool has(const std::string &id) const;
  const Structure &get(const std::string &id) const;
  Structure &getMut(const std::string &id);
  void remove(const std::string &id);
  std::vector<std::string> ids() const;
  std::vector<Structure> all() const;
  std::size_t count() const;
  int levels(const std::string &type) const;
  int typeCount(const std::string &type) const;
  void replace(const std::vector<Structure> &items);

 private:
  std::map<std::string, Structure> items_;
};

std::string opsResourceTail(const State &state);
void opsAddResources(State &state, const Resources &gains);

class OperationEngine {
 public:
  OperationEngine(State &state, Registry &registry) : state_(state), registry_(registry) {}
  std::string build(const std::string &id, const std::string &type);
  std::string upgrade(const std::string &id);
  std::string demolish(const std::string &id);
  std::vector<std::string> tick(int turns);
  i64 refresh(int famine = 0);

 private:
  void pay(const Resources &cost);
  State &state_;
  Registry &registry_;
};

class Journal {
 public:
  struct Snapshot {
    std::string label;
    State state;
    std::vector<Structure> items;
  };

  void clear();
  void record(const std::string &label, const State &state, const std::vector<Structure> &items);
  void dropLast();
  std::size_t depth() const;
  Snapshot rollback(int count);

 private:
  std::deque<Snapshot> entries_;
};

std::vector<Structure> searchFilter(const std::vector<Structure> &items, const std::string *type,
                                    const int *minLevel);
std::vector<Structure> searchSort(std::vector<Structure> items, const std::string &sortKey,
                                  const std::string &order, int era);
std::vector<Structure> searchTop(std::vector<Structure> items, int k);
std::string searchRow(const Structure &st, int era);
std::vector<std::string> searchKeys();
std::vector<std::string> searchOrders();

Metrics metricsRollup(const std::vector<i64> &values);
std::vector<std::string> metricsReport(const State &state, const std::vector<Structure> &items);

}  // namespace engine

#endif
