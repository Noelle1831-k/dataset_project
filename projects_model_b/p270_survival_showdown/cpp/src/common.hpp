#ifndef SHOWDOWN_COMMON_HPP
#define SHOWDOWN_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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

constexpr int HP_CAP = 200;
constexpr int AMMO_CAP = 300;
constexpr int ARMOR_CAP = 100;
constexpr int ENEMY_CAP = 120;
constexpr int MAX_SECTOR = 9;
constexpr int MAX_SNAPSHOTS = 1100;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Weapon {
    int cost;
    int multiplier;
    int reach;
};

struct Player {
    int hp = 0;
    int ammo = 0;
    int armor = 0;
    int sector = 0;
    int base_wave = 0;
    bool alive() const;
};

struct Enemy {
    std::string ident;
    std::string kind;
    int hp = 0;
    int max_hp = 0;
    int threat = 0;
    int sector = 0;
    bool active = true;
    int spawned_tick = 0;
    std::string state_word() const;
};

struct Lexed {
    std::string command;
    std::map<std::string, std::string> tokens;
    std::string error;
    bool blank = false;
};

struct Registry {
    std::unordered_map<std::string, Enemy> items;
    std::vector<std::string> order;
    int active = 0;

    void clear();
    std::string add(const Enemy &enemy);
    Enemy *get(const std::string &ident);
    const Enemy *get(const std::string &ident) const;
    std::vector<Enemy> all() const;
    std::vector<Enemy> snapshot() const;
    void restore(const std::vector<Enemy> &enemies);
    int active_count() const;
    int total() const;
    int down_count() const;
};

struct Snapshot {
    Player player;
    std::vector<Enemy> enemies;
    i64 score = 0;
    int kills = 0;
    int tick = 0;
};

struct Journal {
    std::vector<Snapshot> snapshots;

    void clear();
    std::string record(const Snapshot &state);
    int depth() const;
    bool can_rollback(int steps) const;
    bool rollback(int steps, Snapshot &state);
};

struct Engine {
    bool initialized = false;
    Player player;
    Registry registry;
    Journal journal;
    i64 score = 0;
    int kills = 0;
    int tick = 0;

    bool handle(const std::string &command,
                const std::map<std::string, std::string> &tokens,
                std::vector<std::string> &lines);
};

Lexed lex_tokenize(const std::string &line);
bool lex_int(const std::string &text, i64 low, i64 high, i64 &out);
bool lex_ident(const std::string &text);
bool lex_choice(const std::string &text, const std::vector<std::string> &allowed);
std::string lex_keys(const std::map<std::string, std::string> &tokens,
                     std::initializer_list<const char *> required,
                     std::initializer_list<const char *> optional = {});

const std::vector<std::string> &dom_kinds();
const std::vector<std::string> &dom_weapons();
const std::vector<std::string> &dom_supplies();
const Weapon &dom_weapon(const std::string &key);
int dom_supply_price(const std::string &kind);
std::string dom_supply_field(const std::string &kind, int &cap);
Player dom_build_player(int hp, int ammo, int armor, int sector, int wave);
Enemy dom_build_enemy(const std::string &ident, const std::string &kind,
                      int hp, int threat, int sector, int tick);
int dom_current_wave(const Player &player, int kills);

i64 met_mean(const std::vector<int> &values);
int met_median(const std::vector<int> &sorted_values);
int met_percentile(const std::vector<int> &sorted_values, int percent);
std::string met_state(const Player &player, i64 score, int kills, int wave,
                      int tick, const Registry &registry);
std::string met_summary(const Player &player, const Registry &registry,
                        i64 score, int kills, int tick);
std::string met_filter_header(int matches, int returned, int total);
std::string met_enemy(const Enemy &enemy);

bool search_filter(const Registry &registry,
                   const std::map<std::string, std::string> &tokens,
                   std::vector<std::string> &lines, std::string &error);

}  // namespace engine

#endif
