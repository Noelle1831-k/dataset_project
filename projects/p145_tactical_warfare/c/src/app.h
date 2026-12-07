#ifndef TACTICAL_APP_H
#define TACTICAL_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 64
#define MAX_TOKENS 12
#define TOKEN_LEN 128
#define MAX_LINE 1024
#define MAX_ID 32
#define MAX_RECORDS 2048

typedef struct {
  char uid[MAX_ID];
  int side;
  int kind;
  int x;
  int y;
  int hp;
  int atk;
  int mov;
  int active;
} Unit;

typedef struct {
  int width;
  int height;
  int capacity;
  Unit units[MAX_UNITS];
  int count;
  int tick;
  int kills;
  bool initialized;
} Battlefield;

typedef struct {
  int tag;
  char uid[MAX_ID];
  Unit snap;
  int px;
  int py;
  int pactive;
  bool killed;
  int attacker_active;
} Record;

typedef struct {
  Record records[MAX_RECORDS];
  int count;
} History;

typedef struct {
  char items[MAX_TOKENS][TOKEN_LEN];
  int count;
} Tokens;

typedef struct {
  char line[TOKEN_LEN];
  bool has_record;
  Record record;
} MutResult;

typedef struct {
  int alive;
  int allies;
  int enemies;
  int hp_total;
  int hp_avg;
  int atk_total;
  int atk_avg;
  int kills;
  int tick;
} Aggregate;

int tokenize_line(const char *line, Tokens *tokens);
bool is_int(const char *tok);
bool parse_uint(const char *tok, long long *out);
int parse_side(const char *tok);
int parse_kind(const char *tok);
bool valid_id(const char *tok);
bool in_bounds(long long value, long long lo, long long hi);
int chebyshev(int x0, int y0, int x1, int y1);

void bf_init(Battlefield *bf);
void bf_reset(Battlefield *bf, int width, int height, int cap, bool init);
Unit *bf_get(Battlefield *bf, const char *uid);
bool bf_exists(Battlefield *bf, const char *uid);
bool bf_add(Battlefield *bf, const Unit *unit);
bool bf_remove(Battlefield *bf, const char *uid);
void bf_restore(Battlefield *bf, const Unit *snap);
Unit *bf_occupants(Battlefield *bf, int x, int y);
int bf_live(Battlefield *bf, Unit *out);

int terrain_bonus(int x, int y);
MutResult recruit_unit(Battlefield *bf, const Tokens *tokens);
MutResult move_unit(Battlefield *bf, const Tokens *tokens);
MutResult act_unit(Battlefield *bf, const Tokens *tokens);

void hist_clear(History *hist);
void hist_push(History *hist, const Record *record);
int hist_depth(History *hist);
bool replay(Battlefield *bf, const Record *record);
void hist_undo(Battlefield *bf, History *hist);

void query_scan(Battlefield *bf, const Tokens *tokens);
int count_side(Battlefield *bf, int side);
int matches_unit(const Unit *unit, int side, int kind, const int *box);

void rank_units(Battlefield *bf, const Tokens *tokens);
int score_of(const Unit *unit);
int compare_units(const Unit *first, const Unit *second);

Aggregate analytics_aggregate(Battlefield *bf);
void analytics_stats(Battlefield *bf);

void cmd_init(Battlefield *bf, History *hist, const Tokens *tokens);
void dispatch(Battlefield *bf, History *hist, const Tokens *tokens);
int run(void);

#endif
