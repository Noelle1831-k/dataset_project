#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iomanip>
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
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

class ProtocolError : public std::exception {
public:
    explicit ProtocolError(std::string code) : code_(std::move(code)) {}
    const char *what() const noexcept override { return code_.c_str(); }
    const std::string &code() const { return code_; }

private:
    std::string code_;
};

namespace lex {
struct Parsed {
    bool blank = false;
    std::string command;
    Args args;
};

Parsed parseLine(const std::string &raw);
bool hasArg(const Args &args, const std::string &key);
i64 decodeInt(const Args &args, const std::string &key,
              bool required = false, i64 fallback = 0);
std::string decodeText(const Args &args, const std::string &key,
                       bool required = false, const std::string &fallback = "");
void ensureArgs(const Args &args, const std::vector<std::string> &allowed);
} // namespace lex

struct Weapon {
    int range;
    int damage;
};

const Weapon *findWeapon(const std::string &name);
bool validTeam(const std::string &name);

struct Player {
    std::string id;
    std::string team;
    std::string weapon;
    i64 hp = 0;
    i64 armor = 0;
    i64 x = 0;
    i64 y = 0;
    i64 kits = 0;
    i64 kills = 0;
    i64 deaths = 0;
};

bool playerAlive(const Player &player);
std::string playerStatus(const Player &player);
bool playerInZone(const Player &player, i64 radius);
i64 playerScore(const Player &player, i64 radius);
i64 playerDistance(const Player &left, const Player &right);
Player buildPlayer(const Args &args, i64 size);

struct Snapshot {
    i64 tick = 0;
    i64 size = 0;
    i64 radius = 0;
    std::vector<Player> players;
};

class Registry {
public:
    void clear();
    void add(const Player &player);
    Player *get(const std::string &id);
    bool remove(const std::string &id);
    void replace(const std::vector<Player> &players);
    const std::map<std::string, Player> &all() const;
    std::map<std::string, Player> &items();
    std::vector<Player> snapshotPlayers() const;
    std::vector<const Player *> pointers() const;
    std::size_t count() const;
    std::size_t aliveCount() const;
    std::size_t deadCount() const;
    i64 totalKills() const;

private:
    std::map<std::string, Player> players_;
};

class Journal {
public:
    static const std::size_t LIMIT = 256;
    void clear();
    void record(const Snapshot &snapshot);
    std::size_t count() const;
    bool rewind(std::size_t steps, Snapshot &out);

private:
    std::vector<Snapshot> snapshots_;
};

namespace search {
std::vector<const Player *> filterPlayers(const Registry &registry,
                                          const Args &args, i64 radius);
std::vector<const Player *> topPlayers(const Registry &registry,
                                       const Args &args, i64 radius);
} // namespace search

namespace metrics {
std::string playerLine(const Player &player, i64 radius);
std::string statsLine(const Registry &registry, i64 tick, i64 radius);
} // namespace metrics

class BattleEngine {
public:
    BattleEngine();
    std::string initMatch(const Args &args);
    std::string registerPlayer(const Args &args);
    std::string act(const Args &args);
    std::string zone(const Args &args);
    std::string rollback(const Args &args);
    std::string query(const Args &args);

private:
    Registry registry_;
    Journal journal_;
    i64 tick_ = 0;
    i64 size_ = 100;
    i64 radius_ = 100;
    bool initialized_ = false;

    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    Player *requirePlayer(const std::string &id);
    std::string movePlayer(Player &player, const Args &args);
    std::string attackPlayer(Player &player, const Args &args);
    std::string healPlayer(Player &player, const Args &args);
    std::string retirePlayer(Player &player, const Args &args);
};

} // namespace engine
