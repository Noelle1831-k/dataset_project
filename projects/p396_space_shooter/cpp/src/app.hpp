#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_ENEMIES = 256;
const int MAX_HISTORY = 64;
const int KIND_WEIGHT[3] = {0, 20, 100};
const char *const KIND_NAMES[3] = {"DRONE", "TURRET", "BOSS"};
const char *const MODULE_NAMES[3] = {"WEAPON", "SHIELD", "ENGINE"};

struct Enemy {
    std::string id;
    int kind;
    int x;
    int y;
    int hp;
    int bounty;
    bool alive;
};

struct Game {
    bool initialized;
    int level;
    int hp;
    int max_hp;
    int weapon;
    int shield;
    int engine;
    int credits;
    int kills;
    int shots;
    std::vector<Enemy> enemies;
};

struct History {
    std::vector<Game> snaps;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &tok, int &out);
bool in_range(int value, int lo, int hi);
bool valid_id(const std::string &tok);
int kind_index(const std::string &tok);
int module_index(const std::string &tok);
std::string err(const std::string &code);

Game make_game();
int base_hp(int kind, int level);
int base_bounty(int kind, int level);
int setup_level(Game &game, int level);
Enemy *find_enemy(Game &game, const std::string &eid);
std::vector<Enemy *> alive_enemies(Game &game);
int alive_count(const Game &game);
int threat(const Enemy &enemy);
void take_snapshot(const Game &game, Game &out);
void load_snapshot(Game &game, const Game &snap);

void history_clear(History &history);
int history_depth(const History &history);
void history_record(History &history, const Game &game);
bool history_undo(History &history, Game &game);

std::vector<std::string> handle_init(Game &game, History &history,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> handle_spawn(Game &game, History &history,
                                      const std::vector<std::string> &tokens);
std::vector<std::string> handle_move(Game &game, History &history,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> handle_fire(Game &game, History &history,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> handle_upgrade(Game &game, History &history,
                                        const std::vector<std::string> &tokens);
std::vector<std::string> handle_undo(Game &game, History &history,
                                     const std::vector<std::string> &tokens);

std::vector<std::string> handle_list(Game &game,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> handle_state(Game &game, History &history,
                                      const std::vector<std::string> &tokens);
std::vector<std::string> handle_rank(Game &game,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> handle_stats(Game &game,
                                      const std::vector<std::string> &tokens);

std::vector<std::string> dispatch(Game &game, History &history,
                                  const std::vector<std::string> &tokens);

#endif
