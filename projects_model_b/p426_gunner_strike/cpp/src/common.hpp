#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, Syntax, Range, NotInit, AlreadyInit, NotFound, Dead, Ammo, Score, Empty, Command };

struct Enemy {
    i64 eid = 0;
    std::string kind;
    i64 x = 0;
    i64 y = 0;
    i64 hp = 0;
    i64 maxHp = 0;
    i64 bounty = 0;
    std::string status = "alive";
};

struct RunState {
    bool initialized = false;
    i64 level = 0;
    i64 hp = 0;
    i64 maxHp = 0;
    i64 ammo = 0;
    i64 score = 0;
    i64 x = 0;
    i64 y = 0;
    i64 turn = 0;
    i64 kills = 0;
    i64 moves = 0;
    i64 upgrades = 0;
    i64 damageDealt = 0;
    i64 damageLevel = 0;
    i64 armorLevel = 0;
    i64 magLevel = 0;
};

struct Result {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

struct Request {
    bool present = false;
    bool valid = true;
    std::string command;
    std::map<std::string, std::string> pairs;
};

struct Registry {
    std::vector<Enemy> enemies;
    std::unordered_map<i64, std::size_t> positions;
    void replace(std::vector<Enemy> next);
    Enemy *get(i64 eid);
    std::vector<Enemy *> alive();
    std::vector<Enemy *> dead();
    std::size_t count() const;
    std::size_t countStatus(const std::string &status) const;
    i64 hpTotal() const;
};

struct Snapshot {
    RunState state;
    std::vector<Enemy> enemies;
};

struct Journal {
    std::vector<Snapshot> snapshots;
    i64 rollbacks = 0;
    void clear();
    void record(const RunState &state, const std::vector<Enemy> &enemies);
    bool undo(Snapshot &out);
    std::size_t depth() const;
};

struct OperationEngine {
    RunState state;
    Registry registry;
    Journal journal;
    Result init(const std::map<std::string, std::string> &pairs);
    Result move(const std::map<std::string, std::string> &pairs);
    Result engage(const std::map<std::string, std::string> &pairs);
    Result upgrade(const std::map<std::string, std::string> &pairs);
    Result rollback(const std::map<std::string, std::string> &pairs);
private:
    void snapshot();
};

std::string statusCode(Status status);
Result failure(Status status);
std::string lowerCopy(const std::string &text);
std::string trimCopy(const std::string &text);
bool decodeInt(const std::string &text, i64 low, i64 high, i64 &out);
bool validateKeys(const std::map<std::string, std::string> &pairs,
                  std::initializer_list<const char *> required,
                  std::initializer_list<const char *> optional = {});
Request decodeRequest(const std::string &line);

RunState freshState(i64 level, i64 hp, i64 ammo, i64 score);
std::vector<Enemy> spawnEnemies(i64 level);
i64 clampInt(i64 value, i64 low, i64 high);
bool directionDelta(const std::string &name, i64 &dx, i64 &dy);
bool weaponSpec(const std::string &name, i64 &base, i64 &cost);
bool isAbility(const std::string &name);
i64 upgradeLevel(const RunState &state, const std::string &ability);
i64 upgradeCost(const std::string &ability, i64 level);
bool applyUpgrade(RunState &state, const std::string &ability, i64 &newLevel);

Result runQuery(const RunState &state, Registry &registry,
                const std::map<std::string, std::string> &pairs);
std::string renderEnemy(const Enemy &enemy);
Result buildReport(const RunState &state, Registry &registry, Journal &journal);
} // namespace engine
