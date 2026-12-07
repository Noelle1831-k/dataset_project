#ifndef ARENA_COMMON_HPP
#define ARENA_COMMON_HPP

#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
using Options = std::unordered_map<std::string, std::string>;

enum class Status {
    Ok,
    BadArg,
    NotFound,
    Empty
};

struct CommandError {
    std::string code;
    explicit CommandError(std::string value) : code(std::move(value)) {}
};

inline const int MAX_TOKENS = 10;
inline const int MAX_LINE = 240;
inline const int MAX_PLAYERS = 48;
inline const int MAX_ATK = 60;
inline const int MAX_ARMOR = 40;
inline const std::string ALIVE = "alive";
inline const std::string DOWN = "down";

struct ParsedLine {
    bool blank = true;
    std::string command;
    Options opts;
};

struct Player {
    i64 id = 0;
    std::string name;
    std::string team;
    std::string weapon;
    int max_hp = 0;
    int hp = 0;
    int atk = 0;
    int armor = 0;
    std::string status;
    i64 score = 0;
    i64 kills = 0;
    i64 credits = 0;
};

ParsedLine parseLine(const std::string& line);
i64 parseIntStrict(const std::string& raw);
bool validName(const std::string& text);
void ensureOptions(const Options& opts,
                   std::initializer_list<const char*> allowed,
                   std::initializer_list<const char*> required = {});
i64 readInt(const Options& opts, const char* key, i64 low, i64 high);
std::string readChoice(const Options& opts, const char* key,
                       std::initializer_list<const char*> choices,
                       bool required = true);

Player buildPlayer(i64 id, const std::string& name,
                   const std::string& team, const std::string& weapon);
bool isAlive(const Player& player);
void markDowned(Player& player);
std::string renderPlayer(const Player& player);

struct Registry {
    std::unordered_map<i64, Player> players;
    std::unordered_map<std::string, i64> names;

    bool containsId(i64 id) const;
    bool containsName(const std::string& name) const;
    Status lookup(i64 id, Player*& result);
    void add(const Player& player);
    int count() const;
    std::vector<Player*> allPlayers();
    std::vector<Player> snapshot() const;
    void restore(const std::vector<Player>& roster);
};

struct JournalFrame {
    std::vector<Player> roster;
    i64 tick = 0;
    std::string label;
};

struct Journal {
    std::deque<JournalFrame> frames;

    void push(const std::vector<Player>& roster, i64 tick, const std::string& label);
    std::size_t size() const;
    Status rollback(i64 steps, JournalFrame& result);
    std::vector<std::string> labels() const;
};

struct Operations {
    Registry& registry;
    Journal& journal;
    i64 tick = 0;

    Operations(Registry& target, Journal& history);
    void commit(const std::string& label);
    Player& living(i64 id);
    std::string registerPlayer(const Options& opts);
    std::string act(const Options& opts);
    std::string fire(Player& actor, i64 id, const Options& opts);
    std::string upgrade(const Options& opts);
    std::string rollback(const Options& opts);
};

struct Search {
    Registry& registry;
    explicit Search(Registry& target);
    std::vector<std::string> filtered(const Options& opts);
    std::vector<std::string> leaderboard(const Options& opts);
};

struct MetricsData {
    i64 players = 0;
    i64 alive = 0;
    i64 down = 0;
    i64 red = 0;
    i64 blue = 0;
    i64 total_score = 0;
    i64 avg_score = 0;
    i64 median = 0;
    i64 p25 = 0;
    i64 p75 = 0;
    i64 max_score = 0;
    i64 min_score = 0;
    i64 outliers = 0;
};

struct Metrics {
    Registry& registry;
    explicit Metrics(Registry& target);
    MetricsData compute() const;
    std::string report(i64 tick) const;
};

}  // namespace engine

#endif
