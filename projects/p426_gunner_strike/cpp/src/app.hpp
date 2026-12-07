#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_ENEMIES = 12;
const int MAX_HISTORY = 20;
const int X_LIMIT = 500;

struct Enemy {
    std::string id;
    int hp;
    int maxhp;
    int armor;
    int reward;
    bool alive;
};

struct Snapshot {
    int init;
    int hp;
    int maxhp;
    int ammo;
    int score;
    int tick;
    int x;
    int kills;
    int combo;
    int best;
    int power;
    int armor_rank;
    int ammo_up;
    std::vector<Enemy> enemies;
};

struct Game {
    int init;
    int hp;
    int maxhp;
    int ammo;
    int score;
    int tick;
    int x;
    int kills;
    int combo;
    int best;
    int power;
    int armor_rank;
    int ammo_up;
    std::vector<Enemy> enemies;
    std::vector<Snapshot> history;
};

struct Weapon {
    int cost;
    int base;
};

int parse_int(const std::string &text, int *out);
bool parse_id(const std::string &text, std::string *out);
bool weapon_lookup(const std::string &name, Weapon *out);
int ability_index(const std::string &name);
int upgrade_cost(int ability, int rank);

void state_new(Game &game);
void state_reset(Game &game, int hp, int ammo);
int find_enemy(const Game &game, const std::string &id);
int add_enemy(Game &game, const std::string &id, int hp, int armor, int reward);
int roster_size(const Game &game);
int alive_count(const Game &game);

std::string cmd_init(Game &game, const std::vector<std::string> &args);
std::string cmd_spawn(Game &game, const std::vector<std::string> &args);
std::string cmd_fire(Game &game, const std::vector<std::string> &args);
std::string cmd_move(Game &game, const std::vector<std::string> &args);
std::string cmd_upgrade(Game &game, const std::vector<std::string> &args);

void history_push(Game &game);
int history_depth(const Game &game);
std::string cmd_undo(Game &game);

std::string cmd_state(const Game &game);
int select_enemies(const Game &game, const std::string &mode, std::vector<Enemy> &out);

bool enemy_less(const Enemy &left, const Enemy &right);
void ordered_enemies(const Game &game, std::vector<Enemy> &out);
std::string cmd_rank(const Game &game, const std::vector<std::string> &args);

int mean_hp(const Game &game);
int health_percent(const Game &game);
std::string cmd_stats(const Game &game);

#endif
