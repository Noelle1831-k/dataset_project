#ifndef APP_HPP
#define APP_HPP

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Enemy {
    int id;
    int hp;
    int max_hp;
    int armor;
    int threat;
    int alive;
};

struct Snapshot {
    int level;
    int energy;
    int max_energy;
    int stealth;
    int position;
    int score;
    int tick;
    int defeated;
    int down;
    std::vector<Enemy> enemies;
};

struct GameState {
    int level = 0;
    int energy = 0;
    int max_energy = 0;
    int stealth = 0;
    int position = 0;
    int score = 0;
    int tick = 0;
    int defeated = 0;
    int down = 0;
    std::vector<Enemy> enemies;
    std::vector<Snapshot> history;
};

struct Summary {
    int alive;
    int threat_total;
    int avg_hp;
    int max_threat;
};

extern const int MAX_HISTORY;

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int &value);
bool parse_args(const std::vector<std::string> &tokens, int count, std::vector<int> &values);
bool in_range(int value, int low, int high);
int clamp_value(int value, int low, int high);

GameState new_state();
int rooms_for(int level);
std::vector<Enemy> generate_enemies(int level);
Enemy *find_enemy(GameState &state, int enemy_id);
std::vector<Enemy> alive_enemies(const GameState &state);
Snapshot make_snapshot(const GameState &state);
int weapon_damage(const std::string &name);

std::string engage(GameState &state, int enemy_id, const std::string &weapon);
std::string move_step(GameState &state, int steps);

void record_history(GameState &state);
int history_depth(const GameState &state);
bool undo_state(GameState &state, int &tick_out);
void clear_history(GameState &state);

bool comes_after(const Enemy &left, const Enemy &right);
std::vector<Enemy> rank_enemies(std::vector<Enemy> items);
bool top_k(GameState &state, int k, std::vector<Enemy> &out);

std::vector<std::string> query_dispatch(GameState &state, const std::vector<std::string> &tokens);

Summary summarize(const GameState &state);
std::string stats_line(const GameState &state);
std::string state_line(const GameState &state);

#endif
