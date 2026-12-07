#ifndef EMPIRE_COMMON_HPP
#define EMPIRE_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
using Tokens = std::map<std::string, std::string>;
constexpr i64 MAX_RESOURCE = 1000000000LL;
constexpr i64 MAX_ARMY = 500000LL;
constexpr int MAX_BUILDINGS = 24;
constexpr int MAX_LEVEL = 3;
constexpr int MAX_TURNS = 10;

enum class Status { Ok, BadArg, NotFound, Empty };

struct BuildSpec {
    i64 gold;
    i64 food;
    i64 score;
    i64 food_yield;
    i64 gold_yield;
};

struct Building {
    std::string id;
    std::string type;
    int level = 1;
    i64 built_turn = 0;
};

struct Snapshot {
    i64 turn = 0;
    i64 gold = 0;
    i64 food = 0;
    i64 army = 0;
    std::vector<Building> buildings;
    i64 raids = 0;
    i64 wins = 0;
    i64 losses = 0;
    i64 alerts = 0;
};

struct Registry {
    bool active = false;
    i64 turn = 0;
    i64 gold = 0;
    i64 food = 0;
    i64 army = 0;
    std::map<std::string, Building> buildings;
    i64 raids = 0;
    i64 wins = 0;
    i64 losses = 0;
    i64 alerts = 0;

    void reset(i64 gold_value, i64 food_value, i64 army_value);
    Building *lookup(const std::string &build_id);
    Building &add(const std::string &build_id, const std::string &kind);
    std::vector<Building> ordered() const;
    int count() const;
    int type_count(const std::string &kind) const;
    int barracks_count() const;
    int total_levels() const;
    Snapshot snapshot() const;
    void load(const Snapshot &snap);
};

struct JournalEntry {
    std::string action;
    Snapshot state;
};

struct Journal {
    std::deque<JournalEntry> entries;
    void clear();
    void record(const Snapshot &snap, const std::string &action);
    int count() const;
    bool take(int steps, Snapshot &out);
};

struct ParseResult {
    std::string command;
    Tokens tokens;
    std::string error;
    bool blank = false;
};

struct LexError {
    std::string key;
};

ParseResult lex_parse(const std::string &line);
i64 lex_uint(const Tokens &tokens, const std::string &key, i64 minimum, i64 maximum);
i64 lex_uint(const Tokens &tokens, const std::string &key, i64 minimum, i64 maximum, i64 fallback);
bool lex_allowed(const Tokens &tokens, std::initializer_list<const char *> allowed);
bool dom_valid_id(const std::string &value);
bool dom_valid_type(const std::string &value);
Building dom_make_building(const std::string &build_id, const std::string &kind, i64 turn);
i64 dom_building_score(const Building &building);
i64 dom_raid_defense(const std::string &target);
const BuildSpec &dom_spec(const std::string &kind);

struct OperationEngine {
    Registry &registry;
    Journal &journal;
    OperationEngine(Registry &reg, Journal &jrn);
    void mark(const std::string &action);
    std::string init(const Tokens &tokens);
    std::string build(const Tokens &tokens);
    std::string recruit(const Tokens &tokens);
    std::string raid(const Tokens &tokens);
    std::string step(const Tokens &tokens);
    std::string rollback(const Tokens &tokens);
};

std::vector<Building> srch_filter(const Registry &registry, const std::string *kind, int min_level);
std::vector<Building> srch_rank(const Registry &registry, int top);
std::vector<Building> srch_range(const Registry &registry, int low_level, int high_level);

struct Stats {
    int count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    int high = 0;
    i64 score = 0;
    i64 power = 0;
};

Stats met_compute(const Registry &registry);
std::string met_state(const Registry &registry);
std::string met_stats(const Registry &registry);
std::vector<std::string> met_filter(const Registry &registry, const std::string *kind, int min_level);
std::vector<std::string> met_rank(const Registry &registry, int top);
std::string met_join(i64 value);
} // namespace engine
#endif
