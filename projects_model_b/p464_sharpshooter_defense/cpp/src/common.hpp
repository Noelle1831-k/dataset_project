#ifndef SHARPSHOOTER_COMMON_HPP
#define SHARPSHOOTER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdint>
#include <deque>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct RifleProfile {
    i64 damage;
    int magazine;
    int range;
};

struct Sniper {
    std::string ident;
    int lane = 0;
    std::string rifle;
    int skill = 0;
    int ammo = 0;
    i64 damage = 0;
    int rangeLimit = 0;
    i64 score = 0;
    int kills = 0;
    int shots = 0;
};

struct Enemy {
    std::string ident;
    int lane = 0;
    int hp = 0;
    int maxHp = 0;
    int speed = 0;
    int reward = 0;
    int progress = 0;
    bool active = true;
};

struct HitResult {
    int remaining = 0;
    bool killed = false;
};

struct Snapshot {
    bool inited = false;
    i64 baseHp = 0;
    int maxTicks = 0;
    int ticks = 0;
    std::unordered_map<std::string, Sniper> snipers;
    std::unordered_map<std::string, Enemy> enemies;
    i64 eliminated = 0;
    i64 breached = 0;
};

struct Registry {
    bool inited = false;
    i64 baseHp = 0;
    int maxTicks = 0;
    int ticks = 0;
    std::unordered_map<std::string, Sniper> snipers;
    std::unordered_map<std::string, Enemy> enemies;
    i64 eliminated = 0;
    i64 breached = 0;

    void reset(i64 health, int limit);
    bool hasId(const std::string& ident) const;
    void addSniper(const Sniper& sniper);
    void addEnemy(const Enemy& enemy);
    Sniper* findSniper(const std::string& ident);
    Enemy* findEnemy(const std::string& ident);
    int activeEnemyCount() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snap);
};

struct Journal {
    std::deque<Snapshot> history;

    void reset();
    void record(const Registry& registry);
    bool rollback(Registry& registry, int steps);
    int depth() const;
};

struct OperationEngine {
    Registry& registry;
    Journal& journal;

    OperationEngine(Registry& reg, Journal& log);
    std::string initialize(const std::vector<std::string>& tokens);
    std::string registerSniper(const std::vector<std::string>& tokens);
    std::string spawn(const std::vector<std::string>& tokens);
    std::string engage(const std::vector<std::string>& tokens);
    std::string step(const std::vector<std::string>& tokens);
    std::string rollback(const std::vector<std::string>& tokens);
};

struct SummaryFields {
    i64 baseHp = 0;
    int ticks = 0;
    int snipers = 0;
    int enemiesActive = 0;
    i64 eliminated = 0;
    i64 breached = 0;
    i64 shots = 0;
    i64 kills = 0;
    i64 meanScore = 0;
    i64 medianScore = 0;
    i64 p90Score = 0;
    int outliers = 0;
};

std::vector<std::string> splitTokens(const std::string& line);
bool parseInteger(const std::string& text, i64 low, i64 high, i64& value);
bool parseId(const std::string& text, std::string& value);
bool parseRifle(const std::string& text, std::string& value);
RifleProfile rifleProfile(const std::string& rifle);
Sniper buildSniper(const std::string& ident, int lane,
                   const std::string& rifle, int skill);
Enemy buildEnemy(const std::string& ident, int lane, int hp,
                 int speed, int reward);
i64 breachDamage(const Enemy& enemy);
HitResult applyHit(Enemy& enemy, i64 damage);

std::vector<const Sniper*> filterSnipers(const Registry& registry, int lane,
                                         i64 minimum,
                                         const std::string& sortKey,
                                         int limit);
std::vector<const Enemy*> filterEnemies(const Registry& registry, int lane,
                                        i64 minimum,
                                        const std::string& sortKey,
                                        int limit);
std::vector<const Sniper*> rankSnipers(const Registry& registry, int limit);
SummaryFields buildSummary(const Registry& registry);
std::string formatSummary(const SummaryFields& fields);
std::string formatSniperRows(const std::vector<const Sniper*>& rows);
std::string formatEnemyRows(const std::vector<const Enemy*>& rows);
std::string formatRank(const std::vector<const Sniper*>& rows);

}  // namespace engine

#endif
