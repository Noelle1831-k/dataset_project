#ifndef APP_HPP
#define APP_HPP

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <vector>

static const int MAX_UNITS = 8;
static const int MAX_ENEMIES = 256;
static const int MAX_HISTORY = 32;
static const int MAX_LEVEL = 5;

struct Rifle {
  std::string name;
  int power;
  int reach;
  int acc;
  int cost;
};

struct Unit {
  std::string id;
  int x;
  int y;
  int rifle_idx;
  int power;
  int reach;
  int acc;
  int level;
  int kills;
  int shots;
  int hits;
  int seed;
};

struct Enemy {
  int id;
  int x;
  int y;
  int hp;
  int max_hp;
};

struct State {
  bool inited;
  int w;
  int h;
  int base_hp;
  int base_max;
  int credits;
  int tick;
  int spawn_index;
  int next_enemy;
  int shots;
  int hits;
  int kills;
  int leaks;
  std::vector<Unit> units;
  std::vector<Enemy> enemies;
};

struct History {
  std::vector<State> frames;
};

extern const Rifle RIFLES[3];

std::vector<std::string> tokenize(const std::string& line);
bool parse_integer(const std::string& text, int& out);
bool valid_id(const std::string& text);
int find_rifle(const std::string& name);
bool in_bounds(const State& state, int x, int y);

State make_state();
State clone_state(const State& src);
void reset_state(State& state, int w, int h, int hp, int credits);
Unit *find_unit(State& state, const std::string& uid);
Enemy *find_enemy(State& state, int eid);
bool tile_taken(const State& state, int x, int y);
bool at_capacity(const State& state);

void history_clear(History& history);
int history_depth(const History& history);
void history_push(History& history, const State& state);
bool history_rollback(History& history, State& state);

Enemy *select_target(State& state, const Unit& unit);
std::vector<Unit> top_units(const State& state, int k);
std::vector<std::string> top_lines(const State& state, int k);

int acc_bps(const Unit& unit);
int mean_kills(const State& state);
int median_kills(const State& state);
std::vector<std::string> stats_lines(const State& state);
std::vector<std::string> rifle_table_lines();

std::vector<std::string> cmd_init(State& state, const std::vector<std::string>& args);
std::vector<std::string> cmd_deploy(State& state, const std::vector<std::string>& args);
std::vector<std::string> cmd_upgrade(State& state, const std::vector<std::string>& args);
std::vector<std::string> cmd_retire(State& state, const std::vector<std::string>& args);
std::vector<std::string> cmd_step(State& state, const std::vector<std::string>& args);
void spawn_enemy(State& state);
int resolve_fire(State& state);
int advance_enemies(State& state);

std::vector<std::string> query_lines(State& state, const std::vector<std::string>& args);

#endif
