#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Exists, NotReady, State, Meter, Range, Unknown };

inline constexpr i64 kMaxMeter = 100;
inline constexpr i64 kKnockoutBonus = 50;
inline constexpr int kMaxSnapshots = 1600;
inline const char *kActive = "active";
inline const char *kKo = "ko";
inline const char *kGuardNone = "none";
inline const char *kGuardHold = "hold";
inline const char *kGuardDodge = "dodge";

struct ParsedLine {
  std::string command;
  std::map<std::string, std::string> args;
};

Status lexParseLine(const std::string &raw, ParsedLine &parsed, bool &blank);
Status lexRequireKeys(const std::map<std::string, std::string> &args,
                      const std::vector<std::string> &allowed,
                      const std::vector<std::string> &required);
Status lexReadInt(const std::map<std::string, std::string> &args,
                  const std::string &key, i64 low, i64 high, bool required,
                  i64 fallback, i64 &out);
Status lexReadText(const std::map<std::string, std::string> &args,
                   const std::string &key, bool required,
                   const std::string &fallback, std::string &out);
Status lexValidateId(const std::string &id);
const char *lexStatusName(Status status);

struct Fighter {
  std::string id;
  i64 hp = 0;
  i64 maxHp = 0;
  i64 attack = 0;
  std::string status = kActive;
  std::string guard = kGuardNone;
  i64 meter = 0;
  i64 score = 0;
  i64 kos = 0;
  Fighter clone() const { return *this; }
  std::string line() const;
};

Fighter domCreateFighter(const std::string &id, i64 hp, i64 maxHp, i64 attack);
int domStanceDivisor(Fighter &target);
void domApplyDamage(Fighter &attacker, Fighter &target, i64 damage);
bool domValidGuard(const std::string &mode);

struct Config {
  i64 rounds = 3;
  i64 maxhp = 100;
  i64 combo = 2;
};

struct Registry {
  std::vector<Fighter> items;
  void reset();
  bool add(const Fighter &fighter);
  Fighter *find(const std::string &id);
  const Fighter *find(const std::string &id) const;
  std::vector<Fighter> all() const;
  std::size_t count() const;
  std::vector<Fighter> snapshot() const;
  void restore(const std::vector<Fighter> &fighters);
  std::size_t activeCount() const;
};

struct Snapshot {
  Config config;
  std::vector<Fighter> fighters;
};

class Journal {
 public:
  int reset(const Snapshot &snapshot);
  int commit(const Snapshot &snapshot);
  bool undo(int steps, Snapshot &restored);
  int revision() const;
  std::size_t count() const;
 private:
  std::vector<Snapshot> snapshots_;
};

class OperationEngine {
 public:
  OperationEngine();
  Status execute(const ParsedLine &parsed, std::vector<std::string> &lines);
 private:
  Snapshot capture() const;
  int commit();
  Status init(const std::map<std::string, std::string> &args,
              std::vector<std::string> &lines);
  Status spawn(const std::map<std::string, std::string> &args,
               std::vector<std::string> &lines);
  Status strike(const std::map<std::string, std::string> &args,
                std::vector<std::string> &lines);
  Status guard(const std::map<std::string, std::string> &args,
               std::vector<std::string> &lines);
  Status special(const std::map<std::string, std::string> &args,
                 std::vector<std::string> &lines);
  Status undo(const std::map<std::string, std::string> &args,
              std::vector<std::string> &lines);
  Status resolvePair(const std::map<std::string, std::string> &args,
                     Fighter *&attacker, Fighter *&target);
  Registry registry_;
  Journal journal_;
  Config config_;
  bool ready_ = false;
};

struct Summary {
  i64 totalScore = 0;
  i64 active = 0;
  i64 ko = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 maxScore = 0;
};
Summary metCompute(const std::vector<Fighter> &fighters);
std::string metSummaryLine(const std::vector<Fighter> &fighters);
Status srchReport(const Registry &registry,
                  const std::map<std::string, std::string> &args,
                  std::vector<std::string> &lines);
}  // namespace engine
