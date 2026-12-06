#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Enemy {
    std::string eid;
    std::string kind;
    int hp;
    int bounty;
    int dist;
    int speed;
};

struct GameState {
    bool initialized;
    int tick;
    int arena;
    int init_radius;
    int shrink_interval;
    int shrink_amount;
    int max_hp;
    int hp;
    int ammo;
    int score;
    int kills;
    int combo;
    int best_combo;
    int shots;
    int hits;
    bool alive;
    std::vector<Enemy> enemies;
};

struct CmdError {
    std::string code;
    explicit CmdError(const std::string &value) : code(value) {}
};

extern const std::vector<std::string> KINDS;
extern const int MAX_ENEMIES;
extern const int AMMO_CAP;

std::vector<std::string> tokenize(const std::string &line);
std::vector<std::string> split_args(const std::string &line, std::string &verb);
int parse_int(const std::string &text, int low, int high);
int parse_int_code(const std::string &text, int low, int high, const std::string &code);
std::string parse_id(const std::string &text);
std::string parse_kind(const std::string &text);
bool is_known_verb(const std::string &verb);

void reset_state(GameState &state, int radius, int interval, int amount, int player_hp);
Enemy *find_enemy(GameState &state, const std::string &eid);
bool add_enemy(GameState &state, const Enemy &enemy);
bool drop_enemy(GameState &state, const std::string &eid);
GameState clone_state(const GameState &state);
int enemy_count(const GameState &state);

void guard_init(const GameState &state);
void guard_alive(const GameState &state);
std::string cmd_init(GameState &state, const std::vector<std::string> &args);
std::string cmd_spawn(GameState &state, const std::vector<std::string> &args);
std::string cmd_attack(GameState &state, const std::vector<std::string> &args);
std::string cmd_tick(GameState &state, const std::vector<std::string> &args);
bool is_mutating(const std::string &verb);

struct History {
    std::vector<GameState> stack;
};

void history_clear(History &history);
void history_record(History &history, const GameState &state);
void history_drop_last(History &history);
int history_depth(const History &history);
GameState history_undo(History &history);
std::string undo_line(const GameState &state);

std::vector<std::string> cmd_list(GameState &state, const std::vector<std::string> &args);
std::string cmd_stats(GameState &state, const std::vector<std::string> &args);

int compare_enemies(const Enemy &left, const Enemy &right);
std::vector<Enemy> rank_enemies(const std::vector<Enemy> &items);
const Enemy *best_enemy(const std::vector<Enemy> &items);
std::string top_ids(const std::vector<Enemy> &items, int k);
int top_bounty(const std::vector<Enemy> &items);
int total_hp(const std::vector<Enemy> &items);
int mean_hp(const std::vector<Enemy> &items);
int median_hp(const std::vector<Enemy> &items);

#endif
