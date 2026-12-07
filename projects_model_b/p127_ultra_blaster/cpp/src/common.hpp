#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

constexpr i64 HULL_CAP = 200;
constexpr i64 SHIELD_CAP = 300;
constexpr i64 ENERGY_CAP = 300;

enum class Status { Ok, BadArg, NotFound, Empty };

class LexError : public std::runtime_error {
public:
    explicit LexError(const std::string &code) : std::runtime_error(code) {}
};

struct Tokenized {
    std::string command;
    Args args;
};

struct World {
    std::string callsign = "ACE";
    std::string weapon = "mk1";
    i64 hull = 100;
    i64 shield = 100;
    i64 energy = 100;
    i64 credits = 100;
    i64 tick = 0;
    i64 score = 0;
    bool gameover = false;
};

struct Enemy {
    std::string id;
    i64 hull = 0;
    i64 maxHull = 0;
    i64 threat = 0;
    i64 bounty = 0;
};

struct DamageResult {
    i64 shield;
    i64 hull;
};

struct MetricsSummary {
    i64 total = 0;
    i64 alive = 0;
    i64 destroyed = 0;
    i64 meanHull = 0;
    i64 medianHull = 0;
    i64 p90Threat = 0;
    i64 maxThreat = 0;
    i64 meanBounty = 0;
    i64 outliers = 0;
};

bool tokenize(const std::string &line, Tokenized &out);
i64 intArg(const Args &args, const std::string &key, i64 fallback, i64 low, i64 high);
std::string stringArg(const Args &args, const std::string &key, const std::string &fallback);
std::string choiceArg(const Args &args, const std::string &key, const std::string &fallback,
                      const std::vector<std::string> &allowed);
void noExtraArgs(const Args &args, const std::vector<std::string> &allowed);

bool validIdentifier(const std::string &text);
i64 weaponFactor(const std::string &weapon);
World buildWorld(const std::string &callsign, const std::string &weapon, i64 hull,
                 i64 shield, i64 energy, i64 credits);
Enemy buildEnemy(const std::string &id, i64 hull, i64 threat, i64 bounty);
std::string enemyState(const Enemy &enemy);
DamageResult absorbDamage(i64 shield, i64 hull, i64 damage);
std::vector<Enemy> cloneEnemies(const std::vector<Enemy> &enemies);

class Registry {
public:
    void reset();
    bool add(const Enemy &enemy);
    Enemy *get(const std::string &id);
    bool contains(const std::string &id) const;
    std::vector<Enemy> ordered() const;
    i64 size() const;
    i64 aliveCount() const;
    i64 destroyedCount() const;
    std::vector<Enemy> snapshot() const;
    void restore(const std::vector<Enemy> &enemies);

private:
    std::map<std::string, Enemy> items_;
};

struct Snapshot {
    World world;
    std::vector<Enemy> enemies;
};

class Journal {
public:
    void clear();
    i64 depth() const;
    void record(const World &world, const std::vector<Enemy> &enemies);
    bool rollback(i64 count, World &world, std::vector<Enemy> &enemies);

private:
    std::vector<Snapshot> snapshots_;
};

class OperationEngine {
public:
    bool active = false;
    World world;
    Registry registry;
    Journal journal;

    std::string init(const Args &args);
    std::string deploy(const Args &args);
    std::string fire(const Args &args);
    std::string boost(const Args &args);
    std::string step(const Args &args);
    std::string undo(const Args &args);
};

class Query {
public:
    explicit Query(const Args &args);
    bool accepts(const Enemy &enemy) const;
    std::vector<Enemy> matches(const std::vector<Enemy> &enemies) const;
    std::vector<Enemy> rank(const std::vector<Enemy> &enemies) const;
    std::vector<Enemy> select(const std::vector<Enemy> &enemies) const;

private:
    std::string filter_;
    std::string sortKey_;
    std::string order_;
    i64 limit_;
};

class MetricsCalculator {
public:
    MetricsSummary summarize(const std::vector<Enemy> &enemies) const;
    std::string header(const World &world, const MetricsSummary &metrics,
                       i64 matched, i64 shown) const;
    std::string row(const Enemy &enemy) const;
};

}  // namespace engine
