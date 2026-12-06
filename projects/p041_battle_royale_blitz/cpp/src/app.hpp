#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Player {
    std::string id;
    int x;
    int y;
    int hp;
    int kills;
    int weapon;
    int vest;
    std::string squad;
};

struct Snapshot {
    std::map<std::string, Player> players;
    int zw;
    int zh;
    int kills;
    int turns;
};

struct Arena {
    int n;
    int zw;
    int zh;
    std::map<std::string, Player> players;
    std::vector<Snapshot> hist;
    int kills;
    int turns;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
bool parse_id(const std::string &tok, std::string &out);
std::string to_upper(const std::string &text);

Player make_player(const std::string &id, int x, int y, int hp, const std::string &squad);
Arena make_arena(int n);
bool in_bounds(const Arena &a, int x, int y);
bool in_zone(const Arena &a, int x, int y);
int clamp_int(int v, int lo, int hi);
bool has_player(const Arena &a, const std::string &id);
Player *get_player(Arena &a, const std::string &id);
int count_alive(const Arena &a);
bool remove_player(Arena &a, const std::string &id);
int chebyshev(const Player &p, const Player &q);
int zone_damage(Arena &a, int dmg);

void record(Arena &a);
int history_depth(const Arena &a);
std::string do_undo(Arena *a, const std::vector<std::string> &args);

std::string do_spawn(Arena *a, const std::vector<std::string> &args);
std::string do_loot(Arena *a, const std::vector<std::string> &args);
std::string do_move(Arena *a, const std::vector<std::string> &args);
std::string do_zone(Arena *a, const std::vector<std::string> &args);
std::string do_attack(Arena *a, const std::vector<std::string> &args);
std::string do_squad(Arena *a, const std::vector<std::string> &args);

std::vector<Player> alive_players_copy(Arena *a);
std::vector<Player> scan_players(Arena *a, const std::string &squad, int min_hp,
    int max_hp, int weapon_min);
int distinct_squads(const std::vector<Player> &players);
int max_weapon(const std::vector<Player> &players);

std::vector<Player> rank_order(const std::vector<Player> &players);
std::vector<Player> rank_top(const std::vector<Player> &players, int limit);
std::string rank_row(int pos, const Player &p);
std::vector<std::string> do_rank(Arena *a, const std::vector<std::string> &args);

int hp_total(const std::vector<Player> &players);
int hp_mean(const std::vector<Player> &players);
int kills_total(const std::vector<Player> &players);
int zone_occupancy(const Arena &a, const std::vector<Player> &players);
std::vector<std::string> stats_report(Arena *a);

void handle_init(Arena *&arena, const std::vector<std::string> &args,
    std::vector<std::string> &out);
void route(Arena *&arena, const std::string &name,
    const std::vector<std::string> &args, std::vector<std::string> &out);

#endif
