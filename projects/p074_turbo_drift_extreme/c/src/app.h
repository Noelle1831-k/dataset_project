#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 32
#define MAX_HISTORY 200
#define MAX_STEP 1000
#define MAX_UNDO 100
#define DEFAULT_TOP 3
#define MAX_TOP 32
#define NAME_LEN 16
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 24
#define LINE_LEN 96

enum { STATE_READY = 0, STATE_DRIFT = 1, STATE_SPIN = 2 };
enum { FIELD_DRIFTS = 0, FIELD_SPINS = 1, FIELD_COMBO = 2 };

typedef struct {
  int id;
  char name[NAME_LEN];
  int grip;
  int power;
  int score;
  int combo;
  int drifts;
  int spins;
  int state;
} Car;

typedef struct {
  int tick;
  Car cars[MAX_CARS];
  int count;
} Snapshot;

typedef struct {
  int init;
  int tick;
  Car cars[MAX_CARS];
  int count;
  Snapshot history[MAX_HISTORY];
  int hist_len;
  int seed_grip;
  int seed_power;
} World;

typedef struct {
  char items[MAX_TOKENS][MAX_TOKEN_LEN];
  int count;
} Tokens;

int tokenize(const char *line, Tokens *out);
int parse_int(const char *tok, int *out);
int in_range(int value, int lo, int hi);
int parse_word(const char *tok, int max_len, char *out);
int parse_id(const char *tok, int *out);
const char *state_name(int state);
int state_from_name(const char *name);

Car make_car(int cid, const char *name, int grip, int power);
void make_world(World *world);
void reset_world(World *world, int grip, int power);
int find_car(const World *world, int cid);
int car_count(const World *world);
int is_full(const World *world);
void clone_cars(const Car *src, int n, Car *dst);

int valid_tier(int tier);
int base_gain(const Car *car, int tier, int quality);
int apply_drift(World *world, Car *car, int tier, int quality);
int advance_tick(World *world);
int step_world(World *world, int n);
const char *add_car(World *world, int cid, const char *name, int grip, int power);

void take_snapshot(const World *world, Snapshot *out);
int record_history(World *world);
void restore_snapshot(World *world, const Snapshot *snap);
int history_depth(const World *world);
const char *undo_last(World *world, int k);
void clear_history(World *world);

void format_car(const Car *car, char *out);
int query_one(const World *world, int cid, char *out);
void sorted_by_id(const World *world, Car *out);
int query_all(const World *world, char lines[][LINE_LEN], int max);
int list_names(const World *world, char out[][NAME_LEN], int max);

int car_less(const Car *a, const Car *b);
void ranked(const World *world, Car *out);
int top_k(const World *world, int top, Car *out);
int rank_lines(const World *world, int top, char lines[][LINE_LEN], int max);
const Car *best_car(const World *world);

int total_score(const World *world);
int max_score(const World *world);
int min_score(const World *world);
int mean_score(const World *world);
int sum_field(const World *world, int field);
int spread_score(const World *world);
int stats_lines(const World *world, char lines[][LINE_LEN], int max);

int dispatch(World *world, const Tokens *tokens, char lines[][LINE_LEN], int *stop);

#endif
