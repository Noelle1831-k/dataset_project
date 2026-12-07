#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_UNITS 8
#define MAX_ENEMIES 256
#define MAX_HISTORY 32
#define MAX_LEVEL 5
#define ID_CAP 20
#define MAX_TOKENS 8
#define TOK_LEN 32
#define LINE_CAP 300
#define ROW_LEN 224

typedef struct {
  char name[8];
  int power;
  int reach;
  int acc;
  int cost;
} Rifle;

typedef struct {
  char id[ID_CAP];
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
} Unit;

typedef struct {
  int id;
  int x;
  int y;
  int hp;
  int max_hp;
} Enemy;

typedef struct {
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
  int unit_count;
  int enemy_count;
  Unit units[MAX_UNITS];
  Enemy enemies[MAX_ENEMIES];
} State;

typedef struct {
  int count;
  State frames[MAX_HISTORY];
} History;

typedef struct {
  int count;
  char rows[LINE_CAP][ROW_LEN];
} Lines;

extern const Rifle RIFLES[3];

int tokenize(char *line, char **tokens, int cap);
bool parse_integer(const char *text, int *out);
bool valid_id(const char *text);
int find_rifle(const char *name);
bool in_bounds(const State *state, int x, int y);

void lines_init(Lines *out);
void lines_put(Lines *out, const char *fmt, ...);

void state_init(State *state);
void state_reset(State *state, int w, int h, int hp, int credits);
void state_clone(const State *src, State *dst);
Unit *find_unit(State *state, const char *uid);
Enemy *find_enemy(State *state, int eid);
bool tile_taken(const State *state, int x, int y);
bool at_capacity(const State *state);

void history_clear(History *history);
int history_depth(const History *history);
void history_push(History *history, const State *state);
bool history_rollback(History *history, State *state);

Enemy *select_target(State *state, const Unit *unit);
int top_units(const State *state, int k, Unit *out, int cap);
void top_lines(const State *state, int k, Lines *out);

int acc_bps(const Unit *unit);
int mean_kills(const State *state);
int median_kills(const State *state);
void stats_lines(const State *state, Lines *out);
void rifle_table_lines(Lines *out);

void cmd_init(State *state, char **args, int argc, Lines *out);
void cmd_deploy(State *state, char **args, int argc, Lines *out);
void cmd_upgrade(State *state, char **args, int argc, Lines *out);
void cmd_retire(State *state, char **args, int argc, Lines *out);
void cmd_step(State *state, char **args, int argc, Lines *out);
void spawn_enemy(State *state);
int resolve_fire(State *state);
int advance_enemies(State *state);

void query_lines(State *state, char **args, int argc, Lines *out);

#endif
