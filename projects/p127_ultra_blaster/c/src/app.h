#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENEMIES 400
#define MAX_HISTORY 256
#define MAX_TOKENS 8
#define TOKEN_LEN 48

#define HULL_START 100
#define HULL_CAP 200
#define FUEL_CAP 300
#define LEVEL_CAP 5
#define QUERY_RADIUS_MAX 30
#define RANK_MAX 50

typedef struct Enemy {
    char id[20];
    int x;
    int y;
    int hp;
    int value;
    int alive;
} Enemy;

typedef struct State {
    int tick;
    int width;
    int height;
    int px;
    int py;
    int hull;
    int fuel;
    int level;
    int score;
    int credits;
    int kills;
    int collisions;
    int over;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} State;

typedef struct History {
    State *items;
    int count;
    int cap;
} History;

typedef struct Tokens {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

void tokens_init(Tokens *tokens);
void tokenize_line(const char *line, Tokens *tokens);
int parse_uint(const char *text, int *out);
int parse_signed(const char *text, int *out);
int parse_id(const char *text, char *out);
int parse_sector(const char *text, int *out);
int bounded(const char *text, int low, int high, int *out);
int bounded_uint(const char *text, int low, int high, int *out);
void fail_text(char *out, const char *code);
void append_text(char *out, const char *text);
void append_int(char *out, int value);
void upper_text(char *text);
int abs_int(int value);

void init_state(State *state, int width, int height, int fuel);
int find_enemy(State *state, const char *eid);
int alive_indices(State *state, int *out);
int clamp_int(int value, int low, int high);
int count_alive(const State *state);

int history_init(History *hist);
void history_record(History *hist, const State *state);
int history_depth(const History *hist);
void history_clear(History *hist);
void history_undo(History *hist, State *state, char *out);

void op_spawn(State *state, History *hist, const Tokens *args, char *out);
void op_move(State *state, History *hist, const Tokens *args, char *out);
void op_fire(State *state, History *hist, const Tokens *args, char *out);
void op_upgrade(State *state, History *hist, const Tokens *args, char *out);

int chebyshev(int ax, int ay, int bx, int by);
void op_query(State *state, const Tokens *args, char *out);
int nearest_index(State *state, int cx, int cy);

int threat_of(const Enemy *enemy);
void order_enemies(State *state, int *indices, int *count);
void op_rank(State *state, const Tokens *args, char *out);

int average_of(const int *values, int n);
int median_of(const int *values, int n);
int total_threat(State *state);
void stat_line(State *state, char *out);
void state_line(State *state, char *out);
void op_stats(State *state, char *out);
void op_state(State *state, char *out);

#endif
