#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status {
    Ok = 0,
    BadArg,
    UnknownCmd,
    DupId,
    NoHunter,
    NoMonster,
    Tier,
    Coins,
    NoHistory,
};

struct ProtocolError {
    Status status;
};

std::string statusCode(Status status);

struct ParsedLine {
    std::string command;
    Args args;
};

struct Monster {
    std::string id;
    std::string zone;
    i64 threat = 0;
    i64 reward = 0;
};

struct Hunter {
    std::string id;
    std::string weapon;
    std::string armor;
    int rank = 0;
    int hunts = 0;
    i64 score = 0;
    i64 coins = 0;
};

struct HuntOutcome {
    bool won = false;
    i64 scoreGain = 0;
    i64 coinGain = 0;
};

struct RollbackInfo {
    int actual = 0;
    int removed = 0;
};

struct Stats {
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    int outliers = 0;
};

bool parseLine(const std::string &line, ParsedLine &parsed);
i64 parseInteger(const std::string &value, i64 low, i64 high,
                 Status code = Status::BadArg);
std::string parseId(const std::string &value);
void requireKeys(const Args &args, const std::vector<std::string> &required,
                 const std::vector<std::string> &optional = {});
std::string literal(const std::string &value,
                    const std::vector<std::string> &choices,
                    Status code = Status::BadArg);

const std::vector<Monster> &monsterCatalog();
int weaponTier(const std::string &name);
int armorTier(const std::string &name);
int tacticBonus(const std::string &name);
std::string tierName(const std::string &slot, int tier);
i64 attackPower(const Hunter &hunter, const std::string &tactic);
HuntOutcome huntRewards(const Hunter &hunter, const Monster &monster,
                        const std::string &tactic);
int rankAfterHunt(int currentRank, int hunts);
Hunter makeHunter(const std::string &id, const std::string &weapon,
                  const std::string &armor, int rank);

class Registry {
  public:
    Registry();
    bool hasHunter(const std::string &id) const;
    Hunter *findHunter(const std::string &id);
    const Monster *findMonster(const std::string &id) const;
    void addHunter(const Hunter &hunter);
    std::vector<Hunter *> allHunters();
    std::vector<const Monster *> allMonsters() const;
    std::size_t hunterCount() const;
    i64 totalScore() const;
    i64 totalHunts() const;

  private:
    std::unordered_map<std::string, Hunter> hunters_;
    std::vector<Monster> monsters_;
};

struct JournalEntry {
    std::string hunterId;
    std::string kind;
    i64 delta = 0;
    Hunter snapshot;
};

class Journal {
  public:
    void record(const Hunter &hunter, const std::string &kind, i64 delta = 0);
    int countFor(const std::string &hunterId) const;
    RollbackInfo rollback(Hunter &hunter, int steps);
    std::vector<i64> scoreGains(const std::string &hunterId = "") const;

  private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
  public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> registerHunter(const Args &args);
    std::vector<std::string> hunt(const Args &args);
    std::vector<std::string> craft(const Args &args);
    std::vector<std::string> replay(const Args &args);

  private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> filterTargets(const Registry &registry,
                                       const Args &args);
std::vector<std::string> leaderboard(const Registry &registry,
                                     const Args &args);
Stats evaluateMetrics(std::vector<i64> values);
std::vector<std::string> buildReport(Registry &registry, const Journal &journal,
                                    const Args &args);

}  // namespace engine

#endif
