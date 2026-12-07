#ifndef WARLORDS_COMMON_HPP
#define WARLORDS_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 kMaxGold = 99999;
constexpr i64 kMaxTroops = 1000;
constexpr i64 kMaxId = 9999;
constexpr int kCapacity = 64;
constexpr int kMaxLevel = 5;
constexpr int kJournalLimit = 1024;

enum class Terrain { Plains, Forest, Hills, Desert, Coast };
enum class Status {
  Ok, BadArg, BadRange, BadName, BadTerrain, Exists, Capacity,
  NotFound, State, Funds, Limit, Troops, Empty, Unknown
};

struct Warlord {
  i64 ident = 0;
  std::string name;
  Terrain terrain = Terrain::Plains;
  i64 gold = 0;
  i64 troops = 0;
  i64 level = 1;
  i64 territory = 1;
  i64 wins = 0;
  i64 losses = 0;
  bool active = true;
  i64 power() const;
  bool isActive() const;
};

struct Registry {
  std::vector<Warlord> items;
  Warlord* find(i64 ident);
  const Warlord* find(i64 ident) const;
  bool add(const Warlord& entity);
  bool remove(i64 ident);
  bool replace(const Warlord& entity);
  std::vector<Warlord> all() const;
  std::vector<Warlord> active() const;
  int count() const;
  int activeCount() const;
  bool hasCapacity() const;
};

enum class SnapKind { Register, Single, Pair };
struct JournalEntry {
  SnapKind kind = SnapKind::Register;
  i64 ident = 0;
  Warlord first;
  Warlord second;
};

class Journal {
 public:
  void recordRegister(i64 ident);
  void recordSingle(const Warlord& entity);
  void recordPair(const Warlord& first, const Warlord& second);
  int size() const;
  int replay(Registry& registry, int steps);
 private:
  void push(const JournalEntry& entry);
  std::deque<JournalEntry> entries_;
};

Warlord makeWarlord(i64 ident, const std::string& name, Terrain terrain,
                    i64 gold, i64 troops);
i64 attackModifier(Terrain terrain);
i64 defenseModifier(Terrain terrain);
i64 capacityFor(i64 level);
Terrain terrainAt(int index);
const char* terrainName(Terrain terrain);

std::vector<std::string> tokenize(const std::string& line);
bool parseInteger(const std::string& token, i64& value);
bool inRange(i64 value, i64 low, i64 high);
bool validName(const std::string& name);
bool parseTerrain(const std::string& token, Terrain& terrain);
const char* statusName(Status status);

struct CommandResult {
  Status status = Status::Ok;
  std::vector<std::string> lines;
  bool stop = false;
};

class Operations {
 public:
  Operations(Registry& registry, Journal& journal);
  CommandResult registerWarlord(const std::vector<std::string>& args);
  CommandResult recruit(const std::vector<std::string>& args);
  CommandResult upgrade(const std::vector<std::string>& args);
  CommandResult march(const std::vector<std::string>& args);
  CommandResult rollback(const std::vector<std::string>& args);
 private:
  Registry& registry_;
  Journal& journal_;
};

std::vector<Warlord> activeSorted(const Registry& registry);
std::vector<Warlord> filterEntries(const Registry& registry, Terrain terrain,
                                   i64 minimumPower);
std::vector<Warlord> leaderboardEntries(const Registry& registry, int limit);
std::vector<i64> sortedPowers(const std::vector<Warlord>& entities);

struct Metrics {
  i64 total = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 top = 0;
};
Metrics evaluateMetrics(const std::vector<Warlord>& entities);
std::vector<std::string> renderFilter(const std::vector<Warlord>& rows);
std::vector<std::string> renderLeaderboard(
    const std::vector<Warlord>& rows, const std::vector<Warlord>& active);
}  // namespace engine
#endif
