#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 kMaxPower = 999;
constexpr i64 kMaxLevel = 5;
constexpr i64 kMaxEid = 64;
constexpr i64 kMaxLimit = 64;
constexpr i64 kMaxSteps = 64;
constexpr i64 kMaxHpFilter = 10000;
constexpr i64 kMaxUpgrade = 9;
constexpr i64 kClearBounty = 100;

struct ParsedLine {
    std::string command;
    Args args;
    bool empty;
    bool bad_syntax;
};

std::string lex_trim(const std::string &text);
ParsedLine lex_split(const std::string &line);
bool lex_parse_int(const std::string &raw, i64 low, i64 high, i64 &out);
bool lex_exactly(const Args &args, const std::vector<std::string> &required,
                 const std::vector<std::string> &optional);

struct Enemy {
    i64 id;
    std::string name;
    i64 hp;
    i64 max_hp;
    i64 def;
    bool alive;
    i64 damage;
};

i64 dom_weapon_bonus(const std::string &weapon);
bool dom_is_stat(const std::string &stat);
i64 dom_wave_size(i64 level);
std::string dom_enemy_name(i64 eid);
Enemy dom_make_enemy(i64 eid, i64 level);
i64 dom_upgrade_cost(i64 level);
i64 dom_resolve_damage(i64 power, const std::string &weapon, i64 atk_level, i64 defense);
i64 dom_kill_bonus(i64 max_hp);
i64 dom_hp_pool(i64 level);

class Registry {
public:
    void reset(const std::vector<Enemy> &enemies);
    void load(const std::vector<Enemy> &enemies);
    Enemy *get(i64 eid);
    std::vector<Enemy *> all();
    std::vector<Enemy *> alive();
    i64 alive_count() const;
    i64 size() const;

private:
    std::map<i64, Enemy> store_;
};

struct RunState {
    i64 level = 0;
    std::string weapon;
    i64 score = 0;
    i64 kills = 0;
    i64 turn = 0;
    std::map<std::string, i64> upgrades;
};

struct Snapshot {
    RunState state;
    std::vector<Enemy> items;
};

class Journal {
public:
    void clear();
    std::size_t size() const;
    void record(const Snapshot &snapshot);
    bool rollback(std::size_t steps, Snapshot &out);

private:
    std::deque<Snapshot> entries_;
};

class OperationEngine {
public:
    OperationEngine();
    bool armed() const;
    const RunState &state() const;
    const Registry &registry() const;
    Registry &registry();
    std::vector<std::string> handle_init(const Args &args);
    std::vector<std::string> handle_engage(const Args &args);
    std::vector<std::string> handle_upgrade(const Args &args);
    std::vector<std::string> handle_rollback(const Args &args);

private:
    void snapshot();
    RunState state_;
    bool armed_;
    Registry registry_;
    Journal journal_;
};

struct FilterSpec {
    i64 min_hp = 0;
    std::string status = "all";
    std::string sort = "id";
    i64 limit = kMaxLimit;
};

bool srch_parse_filter(const Args &args, FilterSpec &spec);
std::vector<const Enemy *> srch_select(Registry &registry, const FilterSpec &spec);
std::vector<const Enemy *> srch_leaderboard(Registry &registry, std::size_t top);

i64 met_mean(const std::vector<i64> &values);
i64 met_median(const std::vector<i64> &values);
i64 met_p90(const std::vector<i64> &values);
std::vector<std::string> met_report(const RunState &state, Registry &registry,
                                    const std::vector<const Enemy *> &ranked);

}  // namespace engine
